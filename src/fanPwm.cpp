/**
 * @file    fanPwm.cpp
 * @author  Markus Maier
 *
 * @copyright Copyright under CC-BY-NC-SA license https://creativecommons.org/licenses/by-nc-sa/4.0/
 */

#include "driver/ledc.h"

#include "fanPwm.h"

#define PWM_FREQUENCY (25000)

#define PWM_TIMER       LEDC_TIMER_0
#define PWM_MODE        LEDC_LOW_SPEED_MODE
#define PWM_CHANNEL     LEDC_CHANNEL_0
#define PWM_DUTY_RES    LEDC_TIMER_11_BIT
#define PWM_MAX_DOUBLE  (double)((1<<PWM_DUTY_RES)-1)

fanPwm::fanPwm(gpio_num_t pin)
{
   ledc_timer_config_t ledc_timer;
   ledc_channel_config_t ledc_channel;
   // Prepare and then apply the LEDC PWM timer configuration
   ledc_timer.speed_mode       = PWM_MODE;
   ledc_timer.duty_resolution  = PWM_DUTY_RES;
   ledc_timer.timer_num        = PWM_TIMER;
   ledc_timer.freq_hz          = 25000; // 25kHz is the specified PWM frequency for PWM fans
   ledc_timer.clk_cfg          = LEDC_AUTO_CLK;
   ledc_timer.deconfigure      = false;
   ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));
   // Prepare and then apply the LEDC PWM channel configuration
   ledc_channel.gpio_num       = pin;
   ledc_channel.speed_mode     = PWM_MODE;
   ledc_channel.channel        = PWM_CHANNEL;
   ledc_channel.intr_type      = LEDC_INTR_DISABLE;
   ledc_channel.timer_sel      = PWM_TIMER;
   ledc_channel.duty           = 0; // Set duty to 0%
   ledc_channel.hpoint         = 0;
   ledc_channel.sleep_mode     = LEDC_SLEEP_MODE_NO_ALIVE_NO_PD;
   ledc_channel.flags.output_invert = 0;
   ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
}

void fanPwm::updateDutyCycle(double newDutyCycle)
{
   uint32_t dutyCycle_uint = (uint32_t)(PWM_MAX_DOUBLE * newDutyCycle);

   /* Set the PWM value */
   ESP_ERROR_CHECK(ledc_set_duty(PWM_MODE, PWM_CHANNEL, dutyCycle_uint));
   /* Update duty to apply the new value */
   ESP_ERROR_CHECK(ledc_update_duty(PWM_MODE, PWM_CHANNEL));
}
