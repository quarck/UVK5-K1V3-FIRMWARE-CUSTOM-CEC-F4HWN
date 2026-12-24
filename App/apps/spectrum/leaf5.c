/* LIFE leaf: start-up (defaults, radio set-up), radio register save/restore and
 * the key reference. Nothing is saved: every run starts from the same defaults. */
#include "spectrum_app.h"

static const uint8_t reg_id[SP_REGISTER_COUNT] = {
    0x30u, 0x37u, 0x3Du, 0x43u, 0x47u, 0x48u, 0x7Eu,
};

/* Key reference, opened by holding MENU: UP/DOWN turn the page, any other key
 * closes it. The hold that opened it still repeats: held events are ignored. */
void sp_help_render(spectrum_state_t *s)
{
    char line[T_HELP_STRIDE];
    s->A->display_clear();
    for (uint8_t row = 0; row < T_HELP_ROWS; row++) {
        s->A->asset_read((uint16_t)(T_HELP + (s->help_page * T_HELP_ROWS + row) * T_HELP_STRIDE),
                         line, T_HELP_STRIDE);
        s->A->print_tiny(line, 1u, (uint8_t)(row * 8u), false, true);
    }
}

void sp_help_key(spectrum_state_t *s, uint8_t key, bool held)
{
    if (held || key == APP_KEY_INVALID) return;
    if (key == APP_KEY_UP)
        s->help_page = s->help_page ? s->help_page - 1u : T_HELP_PAGES - 1u;
    else if (key == APP_KEY_DOWN)
        s->help_page = s->help_page < T_HELP_PAGES - 1u ? s->help_page + 1u : 0u;
    else {
        s->view = SP_VIEW_SPECTRUM;
        s->menu_long = true;            /* MENU: this same press must not reopen it */
        sp_text_changed();
    }
    s->redraw = true;
}

bool sp_life(spectrum_state_t *s, bool entering)
{
    const app_api_t *const a = s->A;
    if (!entering) {
        for (uint8_t i = 0; i < SP_REGISTER_COUNT; i++)
            a->bk_write(reg_id[i], s->saved_regs[i]);
        return true;
    }

    if (a->radio_ctl(APP_RADIO_INFO, 0u, &s->radio) != 0) return false;

    /* The defaults of every run; state is zeroed by app_main. */
    s->settings.step_index = 9u;                  /* 12.5 kHz    */
    s->settings.step_count = 0u;                  /* 128 samples */
    s->settings.listen_bw = 1u;                   /* 12.5 kHz    */
    s->settings.modulation = s->radio.modulation;
    s->settings.trigger = SP_RSSI_INVALID;
    s->settings.sensitivity = SP_AUTO_NORMAL;
    s->settings.backlight = s->radio.backlight_time != 0u;
    s->settings.move_step = (uint32_t)sp_steps() * sp_step() / 2u;
    s->scan_from_left = true; s->key_prev = APP_KEY_INVALID;
    s->listen_prev = SP_RSSI_INVALID; s->auto_floor = SP_RSSI_INVALID;

    for (uint8_t i = 0; i < SP_REGISTER_COUNT; i++)
        s->saved_regs[i] = a->bk_read(reg_id[i]);

    /* APP_RunSpectrum: the dB window restarts at RearmRuntimeState's;
     * the sweep is centred on the VFO, or starts the scan range. */
    s->settings.db_min = -128; s->settings.db_max = -97;
    const uint32_t rx = a->rx_freq();
    s->initial_f = rx;
    s->current_f = s->radio.scan_start ? s->radio.scan_start
                 : rx - (uint32_t)(sp_steps() / 2u) * sp_step();

    /* Same order as APP_RunSpectrum: RX off first (from on), then the VFO's
     * modulation and the listening filter. The filter's REG_43 then stays for
     * the first sweep, and an AM profile set by the modulation is kept. */
    s->listening = true; sp_toggle_rx(false);
    (void)a->radio_ctl(APP_RADIO_MODULATION, s->settings.modulation, NULL);
    (void)a->radio_ctl(APP_RADIO_FILTER, s->settings.listen_bw, NULL);

    s->hold_reset = true;
    s->running = true; s->new_scan = s->rearm_scan = true;
    sp_text_changed();
    a->backlight_on();
    return true;
}
