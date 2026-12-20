#include "init.h"

/**
 * @brief Вспомогательная функция, которая нужна для включения светодиодов после включения системы
 */
void ReturnOn(void);

/**
 * @brief Обработчик прерываний кнопок "Mode" (PA5) и "Settings" (PA6)
 */
void EXTI9_5_IRQHandler(void);

/**
 * @brief Обработчик прерываний кнопки "Manual" (PC13)
 */
void EXTI15_10_IRQHandler(void);

/**
 * @brief Обработчик прерываний кнопки DMA при окончании передачи данный с АЦП
 */
void DMA2_Stream0_IRQHandler(void);

/**
 * @brief ИСключение при срабатывании таймера
 */
void SysTick_Handler(void);

