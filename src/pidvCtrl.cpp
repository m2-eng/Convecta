/**
 * @file    pidv_controller.cpp
 * @author  Markus Maier
 *
 * @copyright Copyright under CC-BY-NC-SA license https://creativecommons.org/licenses/by-nc-sa/4.0/
 */

#include "pidvCtrl.h"

#include <stdio.h>

pidvCtrl::pidvCtrl( double kp, double ki, double kd, double kv,
                bool usep, bool usei, bool used, bool usev,
                tPdivCtrl_deltaSign deltaSign) {
    cfg.kp = kp;
    cfg.ki = ki;
    cfg.kd = kd;
    cfg.kv = kv;
    cfg.usep = usep;
    cfg.usei = usei;
    cfg.used = used;
    cfg.usev = usev;
    cfg.deltaSign = deltaSign;
}

double pidvCtrl::pidvCtrl_call(double desired, double actual) {
    double delta = 0.0f;
    double out_p = 0.0f;
    double out_i = 0.0f;
    double out_d = 0.0f;
    double out_v = 0.0f;
    double out   = 0.0f;
    /* calculation of the eviation between actual and desired value */
    if (cfg.deltaSign == ePdivCtrl_deltaSign_Inverse)
    {
        delta = desired - actual;
    }
    else
    {
        delta = actual - desired;
    }
    /* calculation of the output values */
    if (cfg.usep) // proportional control
    {
        out_p = delta * cfg.kp;
    }
    else
    {
        out_p = 0.f;
    }

    if (cfg.usei) // integral control
    {
        comp.i = comp.i + delta;
        out_i  = comp.i * cfg.ki;
    }
    else
    {
        comp.i = 0.f;
        out_i  = 0.f;
    }

    // if (cfg.used) // differential control
    // {
    //     out_d = delta * cfg.kd;
    // }

    if (cfg.usev) // feedforward
    {
        out_v = desired * cfg.kv;
    }
    else
    {
        out_v = 0.f;
    }

    /* return the output value */
    if(debugInfoEnabled) {
        printf("  controller: d = %.3f, o_p = %.3f, o_i = %.3f, o_d = %.3f, o_v = %.3f\n", delta, out_p, out_i, out_d, out_v);
    }

    out = out_p + out_i + out_d + out_v;
    return out;
}

void pidvCtrl::enableDebugInfo( void )
{
    debugInfoEnabled = true;
}

void pidvCtrl::disableDebugInfo( void )
{
    debugInfoEnabled = false;
}
