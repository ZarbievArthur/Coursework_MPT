// Здесь будут описаны все прерывания, которые мы определим
#include "it_handlers.h"

extern uint32_t GlobalTickCount;    // Счетчик, который отвечает за включение и выключение светодиодов


void EXTI9_5_IRQHandler(void){

}

void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & EXTI_PR_PR15) {
        EXTI->PR = EXTI_PR_PR15;

        if (ExternInterruptTickCount >= DELAY_BUTTON_FILTER){ //Выполнится, когда пройдёт 100 мс с момента обнуления данной переменной
            Btn1_State = !Btn1_State;       // Просто меняем режим
            Btn2_State = 0;                 // Для плавного регулирования частотой
            Btn3_State = 0;                 // Выбор светодиода будет всегда начинаться с первого светодиода
            ExternInterruptTickCount = 0; //Обнуление счётчика таймера 
            GlobalTickCount = 0; // Обнуляем счетчик времени светодиодов
            
            // Выключаем все светодиоды    
            SET_BIT(GPIOC->BSRR, GPIO_BSRR_BR6 | GPIO_BSRR_BR7);                    // Выключение диодов на порте С одной командой
            SET_BIT(GPIOA->BSRR, GPIO_BSRR_BR4);                                    // Выключение светодиодов на порте А одной командой
            SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR3 | GPIO_BSRR_BR4 | GPIO_BSRR_BR5);    // Выключение светодиодов на порте B одной командой
        }
    }
    if (EXTI->PR & EXTI_PR_PR13){
        EXTI->PR = EXTI_PR_PR13;
        if (ExternInterruptTickCount >= DELAY_BUTTON_FILTER){ //Выполнится, когда пройдёт 100 мс с момента обнуления данной переменной
            if (!Btn1_State){
               Btn2_State++;
                if (Btn2_State > 2){
                    Btn2_State = 0;
                }
            }
            else {
                if (Btn3_State == 0){
                    Mode_Led1++;{
                        if (Mode_Led1 > 2){
                            Mode_Led1 = 0;
                        }
                    }
                }
                else if (Btn3_State == 1){
                    Mode_Led2++;{
                        if (Mode_Led2 > 2){
                            Mode_Led2 = 0;
                        }
                    }
                }
                else if (Btn3_State == 2){
                    Mode_Led3++;{
                        if (Mode_Led3 > 2){
                            Mode_Led3 = 0;
                        }
                    }
                }
                else if (Btn3_State == 3){
                    Mode_Led4++;{
                        if (Mode_Led4 > 2){
                            Mode_Led4 = 0;
                        }
                    }
                }
                else if (Btn3_State == 4){
                    Mode_Led5++;{
                        if (Mode_Led5 > 2){
                            Mode_Led5 = 0;
                        }
                    }
                }
                else {
                    Mode_Led6++;{
                        if (Mode_Led6 > 2){
                            Mode_Led6 = 0;
                        }
                    }
                }
            }

            ExternInterruptTickCount = 0; //Обнуление счётчика таймера 
        }
    }
    if (EXTI->PR & EXTI_PR_PR12){
        EXTI->PR = EXTI_PR_PR12;
        if (ExternInterruptTickCount >= DELAY_BUTTON_FILTER){ //Выполнится, когда пройдёт 100 мс с момента обнуления данной переменной
            Btn3_State++;
            if (Btn3_State > 5){
                Btn3_State = 0;
            }
            ExternInterruptTickCount = 0; //Обнуление счётчика таймера 
        }
    }
}

void DMA2_Stream0_IRQHandler(void){
    if (READ_BIT(DMA2->LISR, DMA_LISR_TCIF0)){
        DMA2->LIFCR = DMA_LIFCR_CTCIF0;
    
    // Внутренние переменные функции
    // static нужен для того, чтобы значения этих переменных между
    // вызовами прерывания сохранялись и не пересоздавались
    static uint8_t first_run = 1;

    if (first_run){
        humidity_filtered = adc_buf[0];
        potentiometer_filtered = adc_buf[1];
        first_run = 0;
    } else {
        // Фильтр для датчика влажности (K = 64 -> сдвиг на 6)
        humidity_filtered = humidity_filtered - (humidity_filtered >> 6) + (adc_buf[0] >> 6) ;
        
        // Фильтр для потенциометра (K = 32 -> сдвиг на 5)
        potentiometer_filtered = potentiometer_filtered - (potentiometer_filtered >> 5) + (adc_buf[1] >> 5);
    }
}
}


/**
 * @brief ИСключение при срабатывании таймера
 */
void SysTick_Handler(void){
    GlobalTickCount++;
    
}

