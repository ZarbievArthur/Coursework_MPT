#include <stdint.h>

// Структура для хранения текущего режима работы системы
typedef enum {
    AUTO_MODE       =  1,
    MANUAL_MODE     =  2,
    ECONOMY_MODE    =  3
} SystemMode_t;

// Структура для хранения текущего состояния системы
typedef enum {
    POWER_ON    = 1,
    POWER_OFF   = 2
} SystemStatus_t;

// Структура для описания работы системы в ручном режиме
typedef enum {
    ON  = 0,
    OFF = 1
} ManualPower_t;

extern volatile SystemMode_t Mode;                  // Переменная, которая хранит текущий режим работы
extern volatile SystemStatus_t Status;              // Переменная, которая хранит текущее состояние системы
extern volatile ManualPower_t Manual;               // Переменная для описания работы двигателя в ручном режиме

extern volatile uint16_t adc_buf[2];             // Массиф-буфер для хранения значений с АЦП
extern volatile uint16_t humidity_filtered; // Отфильтрованная влажность
extern volatile uint16_t potentiometer_filtered; // Отфильтрованное значение потенциометра

