/**
 *  author  Markus Maier
 *  copyrights by Markus Maier
 */

#ifndef PIDVCTRL_H
#define PIDVCTRL_H

/**
 *
 */
typedef enum ePdivCtrl_deltaSign
{
   ePdivCtrl_deltaSign_Standard = 0,
   ePdivCtrl_deltaSign_Inverse  = 1
} tPdivCtrl_deltaSign;

/**
*
*/
typedef struct sPidvCtrl_cfg
{
   double kp;
   double ki;
   double kd;
   double kv;
   bool usep;
   bool usei;
   bool used;
   bool usev;
   tPdivCtrl_deltaSign deltaSign;
} tPidvCtrl_cfg;

typedef struct sPidvCtrl_comp
{
   double i = 0.f;
   double d = 0.f;
} tPidvCtrl_comp;

/**
*
*/
class pidvCtrl
{
private:
   tPidvCtrl_cfg  cfg;
   tPidvCtrl_comp comp;
   bool debugInfoEnabled = false;

public:
   pidvCtrl(double kp, double ki, double kd, double kv,
            bool usep, bool usei, bool used, bool usev,
            tPdivCtrl_deltaSign deltaSign);

   double pidvCtrl_call(double desired, double actual);

   void enableDebugInfo(void);
   void disableDebugInfo(void);
};

#endif
