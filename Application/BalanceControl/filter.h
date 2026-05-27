#ifndef __FILTER_H
#define __FILTER_H

typedef struct {
    float AngleAcc;
    float AngleGyro;
    float Angle;
    float Alpha;
} ComplementaryFilter_t;

void ComplementaryFilter_Init(ComplementaryFilter_t *filter, float alpha);
float ComplementaryFilter_Update(ComplementaryFilter_t *filter, float acc_angle, float gyro_data, float dt);

#endif

