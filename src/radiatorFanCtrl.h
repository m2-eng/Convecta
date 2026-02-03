/**
 *  author  Markus Maier
 *  copyrights by Markus Maier
 */

#ifndef RADIATORFANCTRL_H
#define RADIATORFANCTRL_H

#define LOOP_MAX        4
#define FAN1_PIN_PWM    GPIO_NUM_21
#define FAN1_PIN_TACHO  GPIO_NUM_22

#define TEMP_PIN       GPIO_NUM_14

#define TASK_CYCLE_MS_SPEED  2500
#define TASK_CYCLE_MS_CTRL  10000

// settings for the speed control
#define CTRL_SPEED_USEP true
#define CTRL_SPEED_USEI true
#define CTRL_SPEED_USED false
#define CTRL_SPEED_USEV true

#define CTRL_SPEED_KP 0.10f
#define CTRL_SPEED_KI 0.30f
#define CTRL_SPEED_KD 0.00f
#define CTRL_SPEED_KV 0.75f

// settings for the temperature control
#define CTRL_TEMP_USEP true
#define CTRL_TEMP_USEI true
#define CTRL_TEMP_USED false
#define CTRL_TEMP_USEV false

#define CTRL_TEMP_KP 250.0f
#define CTRL_TEMP_KI 100.0f
#define CTRL_TEMP_KD 0.0f
#define CTRL_TEMP_KV 0.0f

// other settings
#define CTRL_SPEED_RPM_FALLBACK 800.f
#define CTRL_SPEED_RPM_DESIRED  842.f
#define CTRL_SPEED_RPM_MAX      1200.f

#define CTRL_TEMP_SPREAD_DESIRED 10.f
#define CTRL_TEMP_THRESHOLD_OFF  30.f
#define CTRL_TEMP_RETURN         30.f

#define DEBUGINFO_CTRL_SPEED true
#define DEBUGINFO_CTRL_TEMP  true

/* task functions */
extern "C" {
   void vTask_ctrl_speed(void *pvParameter);
   void vTask_ctrl_temp(void *pvParameter);
}

#endif
