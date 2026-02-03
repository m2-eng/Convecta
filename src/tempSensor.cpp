/**
 * @file    tempSensor.cpp
 * @author  Markus Maier
 *
 * @copyright Copyright under CC-BY-NC-SA license https://creativecommons.org/licenses/by-nc-sa/4.0/
 */

#include "tempSensor.h"

#include <stdio.h>

tempSensor::tempSensor( gpio_num_t pin )
{
   // configuration of the 1-wire bus
   onewire_bus_config_t bus_config;
   onewire_bus_rmt_config_t rmt_config;

   bus_config.bus_gpio_num = (int)(pin);
   bus_config.flags.en_pull_up = 0; // enable the internal pull-up resistor in case the external device didn't have one
   rmt_config.max_rx_bytes = 10; // 1byte ROM command + 8byte ROM number + 1byte device command
   ESP_ERROR_CHECK(onewire_new_bus_rmt(&bus_config, &rmt_config, &bus));
   printf( "1-Wire bus installed on GPIO%d\n", (int)(pin) );

   // search for connected 1-wire devices
   onewire_device_iter_handle_t iter = NULL;
   onewire_device_t next_onewire_device;
   esp_err_t search_result = ESP_OK;

   ESP_ERROR_CHECK(onewire_new_device_iter(bus, &iter));
   printf("Device iterator created, start searching...\n");
   do {
      search_result = onewire_device_iter_get_next(iter, &next_onewire_device);
      if (search_result == ESP_OK)
      { // found a new device, let's check if we can upgrade it to a DS18B20
         ds18b20_config_t ds_cfg = {};
         onewire_device_address_t address;
         // check if the device is a DS18B20, if so, return the ds18b20 handle
         if (ds18b20_new_device_from_enumeration(&next_onewire_device, &ds_cfg, &ds18b20s[ds18b20_device_num]) == ESP_OK)
         {
            ds18b20_get_device_address(ds18b20s[ds18b20_device_num], &address);
            printf("Found a DS18B20[%d], address: %016llX\n", ds18b20_device_num, address);
            ds18b20_device_num++;
            if (ds18b20_device_num >= TEMP_SENSORS_NUMBER)
            {
               printf("Max DS18B20 number reached, stop searching...\n");
               break;
            }
         }
         else
         {
            printf("Found an unknown device, address: %016llX\n", next_onewire_device.address);
         }
      }
   } while (search_result != ESP_ERR_NOT_FOUND);
   ESP_ERROR_CHECK(onewire_del_device_iter(iter));
   printf("Searching done, %d DS18B20 device(s) found\n\n", ds18b20_device_num);
}

void tempSensor::getTemperature( double *temperature )
{
   // trigger temperature conversion for all sensors on the bus
   float temp;
   if( ds18b20_device_num > 0)
   {
      ESP_ERROR_CHECK(ds18b20_trigger_temperature_conversion_for_all(bus));
      for (int i = 0; i < ds18b20_device_num; i ++)
      {
         ESP_ERROR_CHECK(ds18b20_get_temperature(ds18b20s[i], &temp));
         temperature[i] = (double)(temp);
      }
   }
}
