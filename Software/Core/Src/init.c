#include "init.h"


/** 
 * @brief Инициализация системы тактирования
*/
void RCC_Init(void){
    // Так как мы будем использовать внутренний RC-генератор
    // на 16 МГц. Корректировать нужную частоту будем
    // через биты HSITRIM
    MODIFY_REG(RCC->CR, RCC_CR_HSITRIM, 0x80U); 
    // В какой регистр заносим, в какой область (она очищается), что заносим

    //Как только очистили, настраиваем делители частот
    CLEAR_REG(RCC->CFGR);
    while(READ_BIT(RCC->CFGR, RCC_CFGR_SWS) != RESET);
    //Очищаем бит, который отвечает за включение
    // модуля PLL
    CLEAR_BIT(RCC->CR, RCC_CR_PLLON);
    // Мы ждем, пока "1" в PLLON не установится в "0" (если такое есть, конечно)
    while(READ_BIT(RCC->CR, RCC_CR_PLLRDY) != RESET);
    // Выключаем внешний кварцевый генератор
    // и систему контроля кварцевого генератора
    CLEAR_BIT(RCC->CR, RCC_CR_HSEON | RCC_CR_CSSON);
    // Ждем, пока не произойдет сброс бита, который отвечает 
    // За включение HSE
    while (READ_BIT(RCC->CR, RCC_CR_HSERDY) != RESET);
    // Также выключаем внешний генератор частоты
    // (не кварцевый резонатор)
    CLEAR_BIT(RCC->CR, RCC_CR_HSEBYP);


    // Теперь начинаем настраивать первый регистр RCC_CR
    // Который отвечает за настройку тактового генератора

    // Запускаем внешний кварцевый резонатор
    SET_BIT(RCC->CR, RCC_CR_HSEON); 
    // И ждем, пока он запустится
    while(READ_BIT(RCC->CR, RCC_CR_HSERDY) == RESET);
    // Еще раз очищаем бит, отвечающий за включение
    // внешнего генератора частота, несвязанного
    // с кварцевым резонатором
    CLEAR_BIT(RCC->CR, RCC_CR_HSEBYP); 
    // Ну и запускаем систему контроля частоты
    // кварцевого резонатора
    SET_BIT(RCC->CR, RCC_CR_CSSON);
    // Перед тем, как настраивать модуль PLL
    // То есть устанавливать бит PLLON в 1,
    // надо настроить регистр RCC_PLLCFGR


    // Настройка регистра RCC_PLLCFGR
    // Сначала очищаем регистр
    CLEAR_REG(RCC->PLLCFGR);
    // Говорим, что источником питания PLL будет
    // HSE (кварцевый генератор) - частота 4 МГц
    SET_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLSRC_HSE);
    // Делим входную частоту на 4 (частота 1 МГц)
    MODIFY_REG(RCC->PLLCFGR, RCC_PLLCFGR_PLLM, 8U << RCC_PLLCFGR_PLLM_Pos);
    // Умножаем частоту на PLL на 360 (частота 360 МГц)
    MODIFY_REG(RCC->PLLCFGR, RCC_PLLCFGR_PLLN_Msk, 360U << RCC_PLLCFGR_PLLN_Pos);
    // Делим получившуюся частоту на 2 (частота 180 МГц) для перефиреции
    CLEAR_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLP_Msk);
    // Запускаем модуль PLL!
    SET_BIT(RCC->CR, RCC_CR_PLLON);
    // Ждем запуска PLL
    while(READ_BIT(RCC->CR, RCC_CR_PLLRDY));


    
    // Настройка регистра RCC_CFGR (отвечает 
    // за тактирование периферии)
    // Выбираем PLL в качестве системной частоты (System clock)
    // Чтобы это сделать необходимо занести значение 10 в
    // бит RCC_CFGR_SW
    MODIFY_REG(RCC->CFGR, RCC_CFGR_SW, RCC_CFGR_SW_PLL);
    // Теперь настраиваем предделитель шины AHB1
    // В нашем случае делим на 1, так как делить частоту нет 
    // необходимости
    MODIFY_REG(RCC->CFGR, RCC_CFGR_HPRE, RCC_CFGR_HPRE_DIV1); 
    // Теперь настраиваем предделитель для шины APB1 
    // В нашем случае мы захотели поделить на 4 (45 МГц), т. к. на эту шину нельзя подавать большую частоту
    MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE1, RCC_CFGR_PPRE1_DIV4);
    // Теперь настраиваем частоту для шины APB2.
    // В нашем случае делим на 2 (90 МГц), т. к. на эту шину нельзя подавать большую частоту
    MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE2, RCC_CFGR_PPRE2_DIV2); 

    // Последнее, что надо настроить - количество циклов задержки при 
    // обращении к FLASH-памяти.
    // Так как напряжение на контроллере 3.3 В, а частота HCLK 
    // (которая, как я понял, численно равна системной частоте) 180 МГц,
    // то нам надо установить 5 wait states (6 CPU циклов задержки)
    MODIFY_REG(FLASH->ACR, FLASH_ACR_LATENCY, FLASH_ACR_LATENCY_5WS);
}

/**
 * @brief Настройка системного таймера
 */
void SysTick_Init(void){
    // На всякий случай отключаем таймер
    CLEAR_BIT(SysTick->CTRL, SysTick_CTRL_ENABLE_Msk);
    //Разрешаем генерерировать прерывания 
    SET_BIT(SysTick->CTRL, SysTick_CTRL_TICKINT_Msk);
    // Устанавливаем источник тактирования
    // AHB без деления
    SET_BIT(SysTick->CTRL, SysTick_CTRL_CLKSOURCE_Msk);SET_BIT(SysTick->CTRL, SysTick_CTRL_CLKSOURCE_Msk);
    // Устанавливаем начальное значение таймера
    // Так как частота AHB составляет 180 МГц, а
    // мы хотим, чтобы частота срабатываниия таймемра
    // была, например, 1 кГц, мы должны
    // установить значение 180 000 - 1
    MODIFY_REG(SysTick->LOAD, SysTick_LOAD_RELOAD_Msk, 179999 << SysTick_LOAD_RELOAD_Pos);
    // Очищаем текущее значение таймера, а вместе
    // с этим очищает и флаг COUNTFLAG в
    // регистре STK_CTRL
    SET_BIT(SysTick->CTRL, SysTick_CTRL_ENABLE_Msk);
}

/**
  * @brief Настройка тактирования периферии GPIO
  */
void GPIO_Init(void){
    // Включаем тактирование портов A, B, C
    SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN);
    
    // Настраиваем светодиоды на выход
    MODIFY_REG(GPIOB->MODER, GPIO_MODER_MODER0_Msk, GPIO_MODER_MODER0_0);   // PB0  - Автоматический режим
    MODIFY_REG(GPIOB->MODER, GPIO_MODER_MODER1_Msk, GPIO_MODER_MODER1_0);   // PB1  - Состояние системы
    MODIFY_REG(GPIOB->MODER, GPIO_MODER_MODER7_Msk, GPIO_MODER_MODER7_0);   // PB7  - Ручной режим
    MODIFY_REG(GPIOB->MODER, GPIO_MODER_MODER13_Msk, GPIO_MODER_MODER13_0); // PB13 - Состояние режима настройки
    MODIFY_REG(GPIOB->MODER, GPIO_MODER_MODER14_Msk, GPIO_MODER_MODER14_0); // PB14 - Экономичный режим
    MODIFY_REG(GPIOB->MODER, GPIO_MODER_MODER15_Msk, GPIO_MODER_MODER15_0); // PB15 - Имитация насоса
    
    // Настраиваем кнопки на вход
    CLEAR_BIT(GPIOA->MODER, GPIO_MODER_MODER5_Msk);                         // PA5  - Кнопка "Mode"
    CLEAR_BIT(GPIOA->MODER, GPIO_MODER_MODER6_Msk);                         // PA6  - Кнопка "Settings"
    CLEAR_BIT(GPIOC->MODER, GPIO_MODER_MODER13_Msk);                        // PC13 - Кнопка "Manual"

    // Настройка каналов АЦП
    MODIFY_REG(GPIOA->MODER, GPIO_MODER_MODER0_Msk, GPIO_MODER_MODER0_0 | GPIO_MODER_MODER0_1);   // PA0 - датчик влажности
    MODIFY_REG(GPIOA->MODER, GPIO_MODER_MODER3_Msk, GPIO_MODER_MODER3_0 | GPIO_MODER_MODER3_1);   // PA3 - потенциометр

    // Регистр OTYPER для светодиодов в Push-Pull
    CLEAR_BIT(GPIOB->OTYPER, GPIO_OTYPER_OT0);
    CLEAR_BIT(GPIOB->OTYPER, GPIO_OTYPER_OT1);
    CLEAR_BIT(GPIOB->OTYPER, GPIO_OTYPER_OT7);
    CLEAR_BIT(GPIOB->OTYPER, GPIO_OTYPER_OT13);
    CLEAR_BIT(GPIOB->OTYPER, GPIO_OTYPER_OT14);
    CLEAR_BIT(GPIOB->OTYPER, GPIO_OTYPER_OT15);

    // Настраиваем скорость работы каждого светодиода. Средняя скорость - 01
    MODIFY_REG(GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEED0_Msk, GPIO_OSPEEDR_OSPEED0_0);
    MODIFY_REG(GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEED1_Msk, GPIO_OSPEEDR_OSPEED1_0);
    MODIFY_REG(GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEED7_Msk, GPIO_OSPEEDR_OSPEED7_0);
    MODIFY_REG(GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEED13_Msk, GPIO_OSPEEDR_OSPEED13_0);
    MODIFY_REG(GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEED14_Msk, GPIO_OSPEEDR_OSPEED14_0);
    MODIFY_REG(GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEED15_Msk, GPIO_OSPEEDR_OSPEED15_0);


    // Убираем подтягивающие резисторы как у светодиодов
    // У кнопок ставим стягивающие  резисторы (Pull Down)
    CLEAR_BIT(GPIOB->PUPDR, GPIO_PUPDR_PUPD0_Msk);
    CLEAR_BIT(GPIOB->PUPDR, GPIO_PUPDR_PUPD1_Msk);
    CLEAR_BIT(GPIOB->PUPDR, GPIO_PUPDR_PUPD7_Msk);
    CLEAR_BIT(GPIOB->PUPDR, GPIO_PUPDR_PUPD13_Msk);
    CLEAR_BIT(GPIOB->PUPDR, GPIO_PUPDR_PUPD14_Msk);
    CLEAR_BIT(GPIOB->PUPDR, GPIO_PUPDR_PUPD15_Msk);
    //
    MODIFY_REG(GPIOA->PUPDR, GPIO_PUPDR_PUPD5_Msk, GPIO_PUPDR_PUPD5_1);
    MODIFY_REG(GPIOA->PUPDR, GPIO_PUPDR_PUPD6_Msk, GPIO_PUPDR_PUPD6_1);
    MODIFY_REG(GPIOC->PUPDR, GPIO_PUPDR_PUPD13_Msk, GPIO_PUPDR_PUPD13_1);
 }


/**
 * @brief Настройка работы DMA
 */
void DMA_Init(void){
    // С ADC1, который используется в работе, читает информацию только DMA2,
    // поэтому необходимо включить тактирование DMA
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;

    // Считывание данных будет происходит по потоку 0 (Stream 0)
    // Перед настройкой канала, его необходимо сначала отключить
    CLEAR_BIT(DMA2_Stream0->CR, DMA_SxCR_EN);
    while(READ_BIT(DMA2_Stream0->CR, DMA_SxCR_EN) != RESET);

    // Сбрасываем все флаги прерываний для Stream0
    DMA2->LIFCR = DMA_LIFCR_CTCIF0 | DMA_LIFCR_CHTIF0 | 
                  DMA_LIFCR_CTEIF0 | DMA_LIFCR_CDMEIF0 | DMA_LIFCR_CFEIF0;

    // Указываем адреса обработки и количество данных 
    DMA2_Stream0->PAR = (uint32_t)&(ADC1->DR);  // Адрес периферии (регистр, в котором хранится результат преобразований АЦП)
    DMA2_Stream0->M0AR = (uint32_t)adc_buf;     // Адрес буфера в памяти (куда записывать данные)
    DMA2_Stream0->NDTR = 2;                     // Количество данных для отправки (один с датчика, второй - с потенциометра)

    // Настройка регистра управления CR
    DMA2_Stream0->CR = 
        (0U << DMA_SxCR_CHSEL_Pos)  |   // Выбор канала 0 для чтения ADC1
        DMA_SxCR_MSIZE_0            |   // Размер отправляемых данных в памяти - 16 бит
        DMA_SxCR_PSIZE_0            |   // Размер получаемых данных с периферии (АЦП) - 16 бит
        DMA_SxCR_MINC               |   // Включаем режим инкрементирования сигнала для последовательной записи значений в массив
        DMA_SxCR_CIRC               |   // Запускаем циклический режим. Если данных нет, DMA переходит в режим ожидания
        DMA_SxCR_TCIE;                  // Включаем прерывание при полной передаче данных
        // Примечание: DIR[1:0] = 00 (Peripheral-to-memory) стоит по умолчанию
        // PINC = 0 (адрес ADC1->DR не меняется) стоит по умолчанию

    // Включение потока 0 у DMA2
    DMA2_Stream0->CR |= DMA_SxCR_EN;
    }

/**
*   @brief Настройка регистров прерывания
*/
void ITR_Init(void){
    // Необходимо включить тактирование периферии SYSCFG,
    // данная периферия получает тактирование от шины APB2.
    // Включаем периферию SYSCFG!
    SET_BIT(RCC->APB2ENR, RCC_APB2ENR_SYSCFGEN); 
    // Так как именно на этой периферии находится регистр
    // SYSCFG_EXTICR, который отвечает за нужный мультиплексор прерываний
    // Больше про этот регистр можно прочитать на странице 294 в мануале
    // а если кратенько, тот внутри каждого такого регистра можно настроить пин
    // одного номера для каждого порта. Короче, проще в мануале посмотреть
    // Настройка прерывания кнопки PC13 (Manual)
    MODIFY_REG(SYSCFG->EXTICR[3], SYSCFG_EXTICR4_EXTI13_Msk, SYSCFG_EXTICR4_EXTI13_PC);
    //Настройка прерываний кнопок PA5 (Mode) и PA6 (Settings)
    MODIFY_REG(SYSCFG->EXTICR[1], SYSCFG_EXTICR2_EXTI5_Msk | SYSCFG_EXTICR2_EXTI6_Msk, SYSCFG_EXTICR2_EXTI5_PA | SYSCFG_EXTICR2_EXTI6_PA);

    // Теперь можно настраивать регистры EXTI
    // Сначала настраивается маскирование в регистре EXTI_IMR для пинов 12, 13, 15
    SET_BIT(EXTI->IMR, EXTI_IMR_MR5);
    SET_BIT(EXTI->IMR, EXTI_IMR_MR6);
    SET_BIT(EXTI->IMR, EXTI_IMR_MR13);
    // Затем настраиваем детектор пока что только для фронта, потому что прерывание будет
    // возникать только при нажатии на кнопку для нивелирования дребезга
    SET_BIT(EXTI->RTSR, EXTI_RTSR_TR5);
    SET_BIT(EXTI->RTSR, EXTI_RTSR_TR6);
    SET_BIT(EXTI->RTSR, EXTI_RTSR_TR13);
    // Настраиваем кнопку PC13 (Manual) на спад
    SET_BIT(EXTI->FTSR, EXTI_FTSR_TR5);
    SET_BIT(EXTI->FTSR, EXTI_FTSR_TR6);
    SET_BIT(EXTI->FTSR, EXTI_FTSR_TR13);

    

    // После настройки внешнего контроллера прерываний
    // переходим к настройке регистров внутреннего контроллера
    // прерываний NVIC
    NVIC_SetPriority(EXTI15_10_IRQn,
         NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 1, 0));
    // А теперь по порядку разбираемм, что вверху происходит
    // Первое: функция  NVIC_SetPriority устанавливает приоритет выполнения соответствующему прерыванию
    // В нее необходимо передать номер прерывания и приоритет, который мы присвоим прерыванию
    // Мы выбрали номер EXTI15_10_IRQn для прерывания, так как именно это прерывания отвечает за пин 13 для каждого порта
    // Далее мы вызываем функцию NVIC_EncodePriorit, которая выбирает приоритет без конфликтов
    // в нее мы передаем все возможные приоритеты (функция NVIC_GetPriorityGrouping()) (от 1 до 15)
    // Далее мы передаем номер приоритета, который можно остановить выполненение обработчика нашего прерывания
    // и последний аргумент - это значение субприоритета. Я так и не понял, что это
    // Применив такую конфигурацию, мы точно можем сказать, что наше прерывание может прервать только прерывания самой
    // системы, которое вызывается самим процессором (?)
    
    // Настройка прерываний кнопок PA5 (Mode) и PA6 (Settings)
    NVIC_SetPriority(EXTI9_5_IRQn,
         NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 1, 0));

    // Настройка приоритета DMA2. Считывание данных извне стоит выше по
    // приоритету нежели обработка нажатий кнопки
    NVIC_SetPriority(DMA2_Stream0_IRQn,
         NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 0, 0));

    // Сбрасываем флаги, которые могли появиться при подаче питания
    EXTI->PR = EXTI_PR_PR5 | EXTI_PR_PR6 | EXTI_PR_PR13;

    // Ну и теперь прерывание нужно сделать активным
    NVIC_EnableIRQ(EXTI15_10_IRQn);
    NVIC_EnableIRQ(EXTI9_5_IRQn);
    NVIC_EnableIRQ(DMA2_Stream0_IRQn);

}

/**
 * @brief Настройка работы АЦП
 * */
void ADC_Init(void){
    // Включаем тактирование АЦП (ADC1)
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    // Настройка предделителя на АЦп (не более 36 МГц)
    // При максимальной частоте шины APB2 90 МГц, то предделитель должен быть равен 4
    MODIFY_REG(ADC->CCR, ADC_CCR_ADCPRE_Msk, ADC_CCR_ADCPRE_0);

    // Настраиваем время выборки (Sample Time)
    // Возьмем 84 цикла. С системными тактами получается 96 циклов
    MODIFY_REG(ADC1->SMPR2, ADC_SMPR2_SMP0_Msk | ADC_SMPR2_SMP1_Msk, (4U << ADC_SMPR2_SMP0_Pos) | (4U << ADC_SMPR2_SMP1_Pos));

    // Настраиваем количество преобразований: N - 1
    MODIFY_REG(ADC1->SQR1, ADC_SQR1_L, 1U << ADC_SQR1_L_Pos);

    // Настраиваем порядок опроса: сначала датчик (PA0), затем потенциометр (PA1)
    ADC1->SQR3 = 0;
    ADC1->SQR3 |= (0U << ADC_SQR3_SQ1_Pos) | (3U << ADC_SQR3_SQ2_Pos);

    // Настраиваем режим сканирование: опрос всех каналов в указанном порядке
    ADC1->CR1 = ADC_CR1_SCAN;

    // Устанавливаем разрешение на работу с DMA и продолжение запросов DMA
    ADC1->CR2 = ADC_CR2_DMA | ADC_CR2_DDS | 
        (6U << ADC_CR2_EXTSEL_Pos)        |     // Запуск преобразования: 0110 = TIM2_TRGO
        ADC_CR2_EXTEN_0;                        // Разрешаем внешний запуск по фронту
    
    // Включаем АЦП
    ADC1->CR2 |= ADC_CR2_ADON;
}

/**
 * @brief Настройка таймера TIM2 для запуска преобразований на АЦП
 */
void TIM2_Init(void){
    // Включаем тактирование таймера TIM2
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    // Останавливаем таймер перед найстройкой
    CLEAR_BIT(TIM2->CR1, TIM_CR1_CEN);

    // Настройка предделителя: SYSCLK = 180 МГЦ
    // На APB2 приходит 45 МГц, следовательно, частота TIM2 - 90 МГц
    // Устанавливаем предделитель на 90, а значение в ARR - 999
    TIM2->PSC = 90 - 1;
    TIM2->ARR = 1000 - 1;

    // Настраиваем выходной триггер на генерацию события (Event)
    MODIFY_REG(TIM2->CR2, TIM_CR2_MMS, TIM_CR2_MMS_1);

    // Генерируем программное событие, чтобы установлены значения
    // предделителя и ARR подгрузились
    TIM2->EGR |= TIM_EGR_UG;

    // Запуск таймера
    TIM2->CR1 |= TIM_CR1_CEN;
}
 





