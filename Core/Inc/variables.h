#ifndef VARIABLES_H
#define VARIABLES_H
#include <stdint.h>

#define HOLDING_TIME    1500    // Время удержания кнопки для долгого нажатия (1.5 с)
#define MINIMUM_TIME    50     // Минимальное время удержания кнопки для предотвращения дребезга 

#define MAXIMUM_HUMIDITY_GET    1600    // Показания с датчика в воде (у.е. АЦП)
#define MAXIMUM_HUMIDITY_THRESHOLD  80  // Максимальный порог влажности, который может настроить пользователь
#define MINIMUM_HUMIDITY_THRESHOLD  50  // Минимальный порог влажности, который может настроить пользователь

#define MAXIMUM_DURATION_WATER  5000    // Максимальная длительность полива, которую может настроить пользователь в экономичном режиме
#define MINIMUM_DURATION_WATER  200     // Минимальная длительность полива, которую может настроить пользователь в экономичном режиме

#define MAXIMUM_DURATION_PAUSE  1000    // Максимальная длительность паузы, которую может настроить пользователь в экономичном режиме
#define MINIMUM_DURATION_PAUSE  200     // Минимальная длительность паузы, которую может настроить пользователь в экономичном режиме

#define MAXIMUM_ADC_VALUE       4060    // Максимальное значение, выдаваемое АЦП
#define MINIMUM_ADC_VALUE       31      // Минимальное значение, выдаваемое на АЦП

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
extern volatile uint16_t humidity_unfiltered;    // Неотфильтрованное значение влажности
extern volatile uint16_t humidity_filtered;      // Отфильтрованная влажность
extern volatile uint16_t potentiometer_unfiltered;// Неотфильтрованное значение потенциометра
extern volatile uint16_t potentiometer_filtered; // Отфильтрованное значение потенциометра
extern volatile uint8_t BtnManualPressed;        // Флаг нажатия кнопки Manual

extern volatile uint8_t     true_humidity;           // Значение влажности - в процентах
extern volatile float       humidity_threshold;      // Настройка порога влажности в пределах от 50 - 80%
extern volatile float       duration_water;          // Настройка длительности полива в пределах 200-5000 мс
extern volatile float       duration_pause;          // Настройка длительности паузы в пределах 200-1000 мс    
extern volatile uint16_t    time;                    // Счетчик времени для экономичного режима
extern volatile uint8_t     Led_state;               // Флаг для отслеживания состояния светодиода
        
#endif