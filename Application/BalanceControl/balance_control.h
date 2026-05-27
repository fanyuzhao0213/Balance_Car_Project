#ifndef __BALANCE_CONTROL_H
#define __BALANCE_CONTROL_H

#include "pid.h"
#include "filter.h"
#include "main.h"


extern PID_t AnglePID;
extern PID_t SpeedPID;
extern PID_t TurnPID;

extern ComplementaryFilter_t BalanceFilter;

extern int16_t LeftPWM, RightPWM;
extern float LeftSpeed, RightSpeed;

void BalanceControl_Init(void);
void BalanceControl_Update(int16_t AX, int16_t AY, int16_t AZ, int16_t GX, int16_t GY, int16_t GZ);
void BalanceControl_HandleBluetooth(void);
void BalanceControl_SetRunFlag(uint8_t flag);
uint8_t BalanceControl_GetRunFlag(void);
void BalanceControl_ShowOLED(void);

#endif




