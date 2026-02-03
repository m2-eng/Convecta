/**
 * @file    main.cpp
 * @author  Markus Maier
 *
 * @copyright Copyright under CC-BY-NC-SA license https://creativecommons.org/licenses/by-nc-sa/4.0/
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "radiatorFanCtrl.h"

extern "C" {
    void app_main(void);
}

void app_main(void)
{
    xTaskCreate(&vTask_ctrl_speed, "speed control task", 2048, NULL, 1, NULL);
    xTaskCreate(&vTask_ctrl_temp,  "temperature control task", 4096, NULL, 1, NULL);
}
