#ifndef __PID_H
#define __PID_H

typedef struct {
    float Kp;
    float Ki;
    float Kd;

    float OutMax;
    float OutMin;

    float OutOffset;

    float ErrorIntMax;
    float ErrorIntMin;

    float Target;
    float Actual;
    float Actual1;
    float Out;

    float Error0;
    float Error1;
    float ErrorInt;
} PID_t;

void PID_Init(PID_t *p);
void PID_Update(PID_t *p);

#endif


