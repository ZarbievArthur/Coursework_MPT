#include "init.h"
#include "it_handlers.h"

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
        if (Status == SYSTEM_ON){
            if (Mode == AUTO_MODE){
                if(true_humidity < humidity_threshold){
                    SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS15);
                } else {
                    SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR15);
                }
            }
            if (Mode == ECONOMY_MODE){
                if ((time <= duration_water) & (true_humidity < humidity_threshold)){
                    SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS15);
                    Led_state = 1;
                } else if (time <= (duration_water + duration_pause)){
                    SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR15);
                    Led_state = 0;
                } else {
                    SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR15);
                    time = 0;
                    Led_state = 0;
                }
            }
        } else {
            SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR15);
        }
    }
}

   