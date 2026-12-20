#include "variables.h"


volatile uint16_t adc_buf[2];
volatile uint16_t humidity_unfiltered = 0;
volatile uint16_t humidity_filtered = 0;
volatile uint16_t potentiometer_unfiltered = 0;
volatile uint16_t potentiometer_filtered = 0;
volatile uint8_t true_humidity = 0;
volatile uint8_t BtnManualPressed = 0;

volatile float      humidity_threshold = 50;
volatile float      duration_water = 200;
volatile float      duration_pause = 200;

volatile uint16_t   time = 0;
volatile uint8_t    Led_state = 0;

volatile SystemMode_t Mode = AUTO_MODE;
volatile SystemStatus_t Status = SYSTEM_ON;
volatile ManualPower_t Manual = MOTOR_OFF;
volatile SettingsStatus_t Set_Status = SETTINGS_OFF;
volatile SettingsParameter_t Parameter = HUMIDITY_THRESHOLD; 

