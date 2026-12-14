#ifndef VARIABLES_H
#define VARIABLES_H
#include <stdint.h>

#define HOLDING_TIME    1500    // Время удержания кнопки для долгого нажатия (1.5 с)
#define MINIMUM_TIME    50     // Минимальное время удержания кнопки для предотвращения дребезга 

// Структура для хранения текущего режима работы системы
typedef enum {
    AUTO_MODE       =  1,
    MANUAL_MODE     =  2,
    ECONOMY_MODE    =  3
} SystemMode_t;

// Структура для хранения текущего состояния системы
typedef enum {
    SYSTEM_ON    = 1,
    SYSTEM_OFF   = 2
} SystemStatus_t;

// Структура для хранения флага настройки режима настроек
typedef enum {
    SETTINGS_ON  = 0,
    SETTINGS_OFF = 1
} SettingsStatus_t;

// Структура для хранения изменения текущего параметра в режиме настроек
typedef enum {
    HUMIDITY_THRESHOLD = 0,
    DURATION_WATER     = 1,
    DURATION_PAUSE     = 2
} SettingsParameter_t;

// Структура для описания работы системы в ручном режиме
typedef enum {
    MOTOR_ON  = 0,
    MOTOR_OFF = 1
} ManualPower_t;

extern volatile SystemMode_t Mode;                  // Переменная, которая хранит текущий режим работы
extern volatile SystemStatus_t Status;              // Переменная, которая хранит текущее состояние системы
extern volatile ManualPower_t Manual;               // Переменная для описания работы двигателя в ручном режиме
extern volatile SettingsStatus_t Set_Status;        // Переменная для хранения флага включения настроек
extern volatile SettingsParameter_t Parameter;      // Переменная для хранения текущей изменяемой переменной в режиме настроек  


extern volatile uint16_t adc_buf[2];             // Массиф-буфер для хранения значений с АЦП
extern volatile uint16_t humidity_filtered; // Отфильтрованная влажность
extern volatile uint16_t potentiometer_filtered; // Отфильтрованное значение потенциометра

#endif