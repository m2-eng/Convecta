/**
 * @file    radiatorFanCtrl.cpp
 * @author  Markus Maier
 *
 * @copyright Copyright under CC-BY-NC-SA license https://creativecommons.org/licenses/by-nc-sa/4.0/
 */

#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"

#include "radiatorFanCtrl.h"

#include "driver/gpio.h"

#include "pidvCtrl.h"
#include "fanPwm.h"
#include "fanTacho.h"
#include "tempSensor.h"
#include "buffer.h"

buffer buf = buffer();

void vTask_ctrl_speed(void *pvParameter)
{
   tBuffer *b;

   fanPwm fan1(FAN1_PIN_PWM);
   fanTacho tacho(FAN1_PIN_TACHO);
   pidvCtrl ctrl_speed( CTRL_SPEED_KP, CTRL_SPEED_KI, CTRL_SPEED_KD, CTRL_SPEED_KV,
                        CTRL_SPEED_USEP, CTRL_SPEED_USEI, CTRL_SPEED_USED, CTRL_SPEED_USEV,
                        ePdivCtrl_deltaSign_Inverse);
   // enable debug information print into console
   if( DEBUGINFO_CTRL_SPEED ) {
      ctrl_speed.enableDebugInfo();
   }
   while(true)
   {
      double dutyCycle = 0.f;
      b = buf.getReadBuffer();

      double speed_actual = tacho.getRPM();
      double speed_actual_norm = speed_actual / CTRL_SPEED_RPM_MAX;

      double speed_desired = b->rpm;
      if(speed_desired > 0.f)
      {
        double speed_desired_norm = speed_desired / CTRL_SPEED_RPM_MAX;
        dutyCycle = ctrl_speed.pidvCtrl_call(speed_desired_norm, speed_actual_norm);
      }
      fan1.updateDutyCycle(dutyCycle);
      if( DEBUGINFO_CTRL_SPEED ) {
         printf("speed control task: fan speed %.frpm, desired %.frpm\n", speed_actual, speed_desired);
      }
      vTaskDelay(TASK_CYCLE_MS_SPEED / portTICK_PERIOD_MS);
   }
}

void vTask_ctrl_temp(void *pvParameter)
{
    double temp[TEMP_SENSORS_NUMBER];
    double tempSpread = 0.f;
    double temp_inlet;
    double temp_return;

    tBuffer *b;

    tempSensor tempSensors(TEMP_PIN);
    pidvCtrl ctrl_temp( CTRL_TEMP_KP, CTRL_TEMP_KI, CTRL_TEMP_KD, CTRL_TEMP_KV,
                        CTRL_TEMP_USEP, CTRL_TEMP_USEI, CTRL_TEMP_USED, CTRL_TEMP_USEV,
                        ePdivCtrl_deltaSign_Standard);

    // section only for development or not yet finished
    b = buf.getWriteBuffer();
    b->rpm = CTRL_SPEED_RPM_DESIRED;
    buf.switchWriteBuffer();
    b = buf.getWriteBuffer();
    b->rpm = CTRL_SPEED_RPM_MAX;
    // end of section

    while(true)
    {
        tempSensors.getTemperature( temp );
        for( int cnt = 0; cnt < tempSensors.ds18b20_device_num; cnt++ )
        {
            if(DEBUGINFO_CTRL_TEMP) {
                printf("Controler task: Temperature Sensor %d = %.3f°C\n", cnt, temp[cnt]);
            }
        }

        if(tempSensors.ds18b20_device_num > 1)
        {
            // get max and min temperature
            if(temp[0] < temp[1])
            {
                temp_inlet = temp[1];
                temp_return = temp[0];
            }
            else
            {
                temp_inlet = temp[0];
                temp_return = temp[1];
            }
        }
        else
        {
            temp_return = CTRL_TEMP_RETURN - CTRL_TEMP_SPREAD_DESIRED; // ensure to reach the return temperature
            temp_inlet = temp[0];
        }

        tempSpread = temp_inlet - temp_return;

        if(DEBUGINFO_CTRL_TEMP) {
            printf("   inlet temperature: %.3f°C\n", temp_inlet);
            printf("   return temperature: %.3f°C\n", temp_return);
            printf("   temperature spread: %.3fK\n", tempSpread);
        }

        b = buf.getWriteBuffer();
        if(tempSensors.ds18b20_device_num == 0)
        {
            // fallback if no temperature sensors are available
            b->rpm = CTRL_SPEED_RPM_FALLBACK;
        }
        else if( ((temp_return > CTRL_TEMP_RETURN) || (temp_inlet > CTRL_TEMP_RETURN)) && (tempSpread > CTRL_TEMP_SPREAD_DESIRED) )
        {
            double speed_desired = ctrl_temp.pidvCtrl_call( CTRL_TEMP_SPREAD_DESIRED, tempSpread );

            if(speed_desired < CTRL_SPEED_RPM_MAX)
            {
                b->rpm = speed_desired;
            }
            else
            {
                b->rpm = CTRL_SPEED_RPM_MAX;
            }
        }
        else // stop the fan
        {
            b->rpm = 0.f;
        }
        buf.switchWriteBuffer();

        vTaskDelay(TASK_CYCLE_MS_CTRL / portTICK_PERIOD_MS);
    }
}
