/**
 *  author  Markus Maier
 *  copyrights by Markus Maier
 */

#ifndef TEMPSENSOR_H
#define TEMPSENSOR_H

#include "driver/gpio.h"

#include "onewire_bus.h"
#include "ds18b20.h"

#define TEMP_SENSORS_NUMBER 4

/**
 *
 */
class tempSensor
{
private:
   onewire_bus_handle_t bus = NULL;
   ds18b20_device_handle_t ds18b20s[TEMP_SENSORS_NUMBER];

public:
   int ds18b20_device_num = 0;

   tempSensor( gpio_num_t pin );
   void getTemperature( double *temperature );
   void getTemperature_sortMaxFirst( double *temperature );
};

#endif
