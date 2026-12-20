// Здесь будут описаны все прерывания, которые мы определим
#include "it_handlers.h"

uint32_t HoldingCounterMode = 0;        // Счетчик для счета времени удержания кнопки Mode
uint32_t HoldingCounterSettings = 0;    // Счетчик для счета времени удержания кнопки Settings

void ReturnOn(){
    if (Mode == AUTO_MODE){
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS0);
    } else if (Mode == MANUAL_MODE){
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS7);
    } else {
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS14);
    }
    if (Set_Status == SETTINGS_ON){
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS13);
    }
}


void EXTI9_5_IRQHandler(void){
    if (EXTI->PR & EXTI_PR_PR5){                    // Кнопка Mode (PA5)
        EXTI->PR = EXTI_PR_PR5;
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR15);
        if (HoldingCounterMode > HOLDING_TIME){     // Долгое нажатие, изменяем состояние системы
            if (Status == SYSTEM_ON){
                Status = SYSTEM_OFF;
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS1);
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR0);
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR7);
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR14);
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR13);
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR15);
                BtnManualPressed = 0;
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
    if (EXTI->PR & EXTI_PR_PR6){                    // Кнопка Settings (PA6)
        EXTI->PR = EXTI_PR_PR6;
        if ((HoldingCounterSettings > HOLDING_TIME) & (Status == SYSTEM_ON)){ // Длинное нажатие - переключаем состояние режима настройки
            if (Set_Status == SETTINGS_OFF){
                Set_Status = SETTINGS_ON;
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS13);
            } else {
                Set_Status = SETTINGS_OFF;
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR13);
            }
        } else {
            if ((HoldingCounterSettings > MINIMUM_TIME) & (Set_Status == SETTINGS_ON) & (Status == SYSTEM_ON)){
                if (Parameter == HUMIDITY_THRESHOLD){
                    Parameter = DURATION_WATER;
                } else if (Parameter == DURATION_WATER){
                    Parameter = DURATION_PAUSE;
                } else {
                    Parameter = HUMIDITY_THRESHOLD;
                }
            }
        }
        HoldingCounterSettings = 0;
    }
}

void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & EXTI_PR_PR13) {
        EXTI->PR = EXTI_PR_PR13;
        if ((Status == SYSTEM_ON) & (Mode == MANUAL_MODE)){
            BtnManualPressed = ~BtnManualPressed;
            if (BtnManualPressed){
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS15);
                Manual = MOTOR_ON;
            } else {
                SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR15);
                Manual = MOTOR_OFF;
            }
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
    humidity_unfiltered = adc_buf[0];
    potentiometer_unfiltered = adc_buf[1];
    if (first_run){
        humidity_filtered = adc_buf[0];
        potentiometer_filtered = adc_buf[1];
        first_run = 0;
    } else {
        // Фильтр для датчика влажности (K = 64 -> сдвиг на 6)
        humidity_filtered = humidity_filtered - (humidity_filtered / 32) + (adc_buf[0] / 32) ;
        
        // Фильтр для потенциометра (K = 32 -> сдвиг на 5)
        potentiometer_filtered = potentiometer_filtered - (potentiometer_filtered / 32) + (adc_buf[1] / 32);
    }
    // Если система включена, считываем показания датчика влажности
    if (Status == SYSTEM_ON){
        true_humidity = humidity_filtered * 100 / MAXIMUM_HUMIDITY_GET ;
    }
    // Если система включена и включен режим настроек, то обновляем параметры, который выбран в режиме настроек
    if ((Status == SYSTEM_ON) & (Set_Status == SETTINGS_ON)){
        if (Parameter == HUMIDITY_THRESHOLD){
            // обновляем порог влажности в любом режиме, если включен режим настроек и включена система
            humidity_threshold = (potentiometer_filtered - MINIMUM_ADC_VALUE) * (MAXIMUM_HUMIDITY_THRESHOLD - MINIMUM_HUMIDITY_THRESHOLD) / (MAXIMUM_ADC_VALUE - MINIMUM_ADC_VALUE) + MINIMUM_HUMIDITY_THRESHOLD;
        } else if (Mode == ECONOMY_MODE) {
            if (Parameter == DURATION_WATER) {
                // Обновляем длительность полива, если включен режим настроек и включен экономичный режим
                duration_water = (potentiometer_filtered - MINIMUM_ADC_VALUE) * (MAXIMUM_DURATION_WATER - MINIMUM_DURATION_PAUSE) / (MAXIMUM_ADC_VALUE - MINIMUM_ADC_VALUE) + MINIMUM_DURATION_WATER;
            } else {
                duration_pause = (potentiometer_filtered - MINIMUM_ADC_VALUE) * (MAXIMUM_DURATION_PAUSE - MINIMUM_DURATION_PAUSE) / (MAXIMUM_ADC_VALUE - MINIMUM_ADC_VALUE) + MINIMUM_DURATION_PAUSE;
            }
        }
    }
    }
}

void SysTick_Handler(void){
    if (READ_BIT(GPIOA->IDR, GPIO_IDR_ID5)){
        HoldingCounterMode++;
    }
    if (READ_BIT(GPIOA->IDR, GPIO_IDR_ID6)){
        HoldingCounterSettings++;
    }
    if ((Mode == ECONOMY_MODE) & (Status == SYSTEM_ON)){
        time++;
    } else {
        time = 0;
    }
}

