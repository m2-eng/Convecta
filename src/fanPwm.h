/**
 *  author  Markus Maier
 *  copyrights by Markus Maier
 */

#ifndef fanPwm_H
#define fanPwm_H

#include "driver/gpio.h"

/**
 *
 */
class fanPwm
{
private:

public:
   fanPwm(gpio_num_t pin);

   void updateDutyCycle(double newDutyCycle);
};

#endif
