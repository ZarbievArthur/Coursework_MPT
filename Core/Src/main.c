#include "init.h"
#include "it_handlers.h"
#define FREQUENCY_0_5_HZ_MS         1000 / 0.5  // 2000 мс      = 2 с
#define FREQUENCY_1_7_HZ_MS         1000 / 1.7  // 588 мс       = 0,588 с
#define FREQUENCY_2_2_HZ_MS         1000 / 2.2  // 454,55 мс    = 0,455 с
#define FLICKER_PERIOD_0_3_HZ_MS    1000 / 0.3  // 3333 мс      = 3,3 c
#define FLICKER_PERIOD_0_8_HZ_MS    1000 / 0.8  // 1250 мс      = 1,25 с
#define FLICKER_PERIOD_1_4_HZ_MS    1000 / 1.4  // 714,29 мс    = 0,714 с

uint32_t GlobalTickCount;
uint8_t LedState = 0;
uint8_t Btn1_State = 0;
uint8_t Btn2_State = 0;
uint8_t Btn3_State = 0;
uint8_t PairLedState = 0;
uint8_t Led1_State = 0;
uint8_t Led2_State = 0;
uint8_t Led3_State = 0;
uint8_t Led4_State = 0;
uint8_t Led5_State = 0;
uint8_t Led6_State = 0;

uint8_t Mode_Led1 = 0;
uint8_t Mode_Led2 = 0;
uint8_t Mode_Led3 = 0;
uint8_t Mode_Led4 = 0;
uint8_t Mode_Led5 = 0;
uint8_t Mode_Led6 = 0;

long Flicker_Led1Frequency = FLICKER_PERIOD_0_3_HZ_MS;
long Flicker_Led2Frequency = FLICKER_PERIOD_0_3_HZ_MS;
long Flicker_Led3Frequency = FLICKER_PERIOD_0_3_HZ_MS;
long Flicker_Led4Frequency = FLICKER_PERIOD_0_3_HZ_MS;
long Flicker_Led5Frequency = FLICKER_PERIOD_0_3_HZ_MS;
long Flicker_Led6Frequency = FLICKER_PERIOD_0_3_HZ_MS;

int main(void) {
    RCC_Init();
    SysTick_Init();
    GPIO_Init();
    DMA_Init();
    ITR_Init();
    ADC_Init();
    TIM2_Init();
    SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS0);
    while (1){
    }
}

   