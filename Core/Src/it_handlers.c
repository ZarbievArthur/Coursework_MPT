// Здесь будут описаны все прерывания, которые мы определим
#include "it_handlers.h"

extern uint32_t GlobalTickCount;    // Счетчик, который отвечает за включение и выключение светодиодов
uint32_t HoldingCounterMode = 0;        // Счетчик для счета времени удержания кнопки Mode
uint32_t HoldingCounterSettings = 0;    // Счетчик для счета времени удержания кнопки Settings

void ReturnOn(){
    if (Mode == AUTO_MODE){
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR0);
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS7);
    } else if (Mode == MANUAL_MODE){
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR7);
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS14);
    } else {
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR14);
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS0);
    }
}


void EXTI9_5_IRQHandler(void){
    if (EXTI->PR & EXTI_PR_PR5){
        EXTI->PR = EXTI_PR_PR5;
        if (HoldingCounterMode > HOLDING_TIME){     // Долгое нажатие, изменяем состояние системы
            if (Status == SYSTEM_ON){
                Status = SYSTEM_OFF;
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS1);
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR0);
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR7);
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR14);
            } else {
                Status = SYSTEM_ON;
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR1);
                ReturnOn();
            } 
        } else {
            if (HoldingCounterMode > MINIMUM_TIME){       // Короткое нажатие, меняем режим при вкллюченной системе и выключенном режиме настроек
                if((Status == SYSTEM_ON) & (Set_Status == SETTINGS_OFF)){
                    if (Mode == AUTO_MODE){
                        Mode = MANUAL_MODE;
                        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR0);
                        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS7);
                    } else if (Mode == MANUAL_MODE){
                        Mode = ECONOMY_MODE;
                        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR7);
                        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS14);
                    } else {
                        Mode = AUTO_MODE;
                        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR14);
                        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS0);
                    }
                }
            }
        }
        HoldingCounterMode = 0;   
    }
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
    if (READ_BIT(GPIOA->IDR, GPIO_IDR_ID5)){
        HoldingCounterMode++;
    }
}

