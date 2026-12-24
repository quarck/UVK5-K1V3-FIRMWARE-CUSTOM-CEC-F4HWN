#include <stdint.h>

#include "ceccommon.h"
#include "cectimer.h"
#include "py32f071_ll_bus.h"
#include "py32f071_ll_tim.h"

#define CEC_TIMER TIM17   // TIM14 samples the audio for the resident APRS RX

volatile uint32_t timeIncVal;

void TIM17_IRQHandler(void)
{
    if (LL_TIM_IsActiveFlag_UPDATE(CEC_TIMER))
    {
        LL_TIM_ClearFlag_UPDATE(CEC_TIMER);
        timeIncVal++;
    }
}

void CECTimer0Enable(uint8_t timerType)
{
    uint32_t periodUs;

    switch (timerType)
    {
    case CEC_TIMER_MSEC:
        periodUs = 1000;
        break;
    case CEC_TIMER_APRS:
        periodUs = 820;
        break;
    case CEC_TIMER_FT8:
        periodUs = 4;
        break;
    default:
        return;
    }

    LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_TIM17);
    LL_TIM_DisableCounter(CEC_TIMER);
    LL_TIM_SetPrescaler(CEC_TIMER, SystemCoreClock / 1000000U - 1U);
    LL_TIM_SetAutoReload(CEC_TIMER, periodUs - 1U);
    LL_TIM_SetCounter(CEC_TIMER, 0);
    LL_TIM_ClearFlag_UPDATE(CEC_TIMER);
    LL_TIM_EnableIT_UPDATE(CEC_TIMER);
    NVIC_ClearPendingIRQ(TIM17_IRQn);
    NVIC_SetPriority(TIM17_IRQn, 2);
    NVIC_EnableIRQ(TIM17_IRQn);
    LL_TIM_EnableCounter(CEC_TIMER);
}

void CECTimer0Disable(void)
{
    LL_TIM_DisableCounter(CEC_TIMER);
    LL_TIM_DisableIT_UPDATE(CEC_TIMER);
    NVIC_DisableIRQ(TIM17_IRQn);
    NVIC_ClearPendingIRQ(TIM17_IRQn);
    LL_TIM_ClearFlag_UPDATE(CEC_TIMER);
}
