// Здесь будут описаны все прерывания, которые мы определим
#include "it_handlers.h"

extern uint32_t GlobalTickCount;    // Счетчик, который отвечает за включение и выключение светодиодов


void EXTI9_5_IRQHandler(void){

}

void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & EXTI_PR_PR15) {
        EXTI->PR = EXTI_PR_PR15;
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

