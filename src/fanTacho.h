/**
 *  author  Markus Maier
 *  copyrights by Markus Maier
 */

#ifndef fanTacho_H
#define fanTacho_H

#include "driver/pulse_cnt.h"
#include "driver/gpio.h"

#include "freertos/FreeRTOS.h"

/**
 *
 */
class fanTacho
{
private:
   pcnt_unit_handle_t pcnt_unit = NULL;
   TickType_t tick_last;

public:
   fanTacho(gpio_num_t pin);

   float getRPM(void);
};

#endif
