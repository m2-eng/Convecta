/**
 * @file    fanTacho.cpp
 * @author  Markus Maier
 *
 * @copyright Copyright under CC-BY-NC-SA license https://creativecommons.org/licenses/by-nc-sa/4.0/
 */

#include "fanTacho.h"

#define PCNT_HIGH_LIMIT 10000
#define PCNT_LOW_LIMIT  -10000

#define PCNT_GLITCH_TIME_NS 1000

fanTacho::fanTacho(gpio_num_t pin)
{
   // configuration of the PCNT unit
   pcnt_unit_config_t unit_config;

   unit_config.high_limit = PCNT_HIGH_LIMIT;
   unit_config.low_limit  = PCNT_LOW_LIMIT;

   ESP_ERROR_CHECK(pcnt_new_unit(&unit_config, &pcnt_unit));

   // configuration of the glitch filter
   pcnt_glitch_filter_config_t filter_config;

   filter_config.max_glitch_ns = PCNT_GLITCH_TIME_NS;
   ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(pcnt_unit, &filter_config));

   // install the PCNT channels
   pcnt_chan_config_t chan_config;
   chan_config.edge_gpio_num = (int)(pin);
   chan_config.level_gpio_num = -1;

   pcnt_channel_handle_t pcnt_chan = NULL;
   ESP_ERROR_CHECK(pcnt_new_channel(pcnt_unit, &chan_config, &pcnt_chan));

   // set edge and level actions for pcnt channels
   ESP_ERROR_CHECK(pcnt_channel_set_edge_action(pcnt_chan, PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_HOLD));

   // add watch points and register callbacks (maybe use for error handling/safe state speed control)
   // see https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/pcnt.html#watch-points

   // enable and start PCNT unit
   ESP_ERROR_CHECK(pcnt_unit_enable(pcnt_unit));
   ESP_ERROR_CHECK(pcnt_unit_clear_count(pcnt_unit));
   ESP_ERROR_CHECK(pcnt_unit_start(pcnt_unit));
}

float fanTacho::getRPM(void)
{
   int pulse_cnt = 0;

   // stop the PCNT during calculation of the fan speed
   ESP_ERROR_CHECK(pcnt_unit_stop(pcnt_unit));

   // calculation of the fan speed
   ESP_ERROR_CHECK(pcnt_unit_get_count(pcnt_unit, &pulse_cnt));

   TickType_t tick_act = xTaskGetTickCount();

   double t_act  = (double)(pdTICKS_TO_MS(tick_act)) / 1000.f;
   double t_last = (double)(pdTICKS_TO_MS(tick_last)) / 1000.f;
   double pulses = (double)(pulse_cnt);

   double dt_s = (t_act - t_last);

   double fanSpeed_rpm = (60.f * pulses) / (2.f * dt_s);

   tick_last = tick_act;

   // restart the PCNT
   ESP_ERROR_CHECK(pcnt_unit_clear_count(pcnt_unit));
   ESP_ERROR_CHECK(pcnt_unit_start(pcnt_unit));

   return fanSpeed_rpm;
}
