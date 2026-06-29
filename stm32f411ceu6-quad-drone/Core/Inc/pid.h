#ifndef PID_H
#define PID_H

#include "madgwick.h"
#include "target.h"
typedef struct {
    float kp, ki, kd;
    float integral;
    float prev_error;
    float integral_limit;
    float output_limit;
} PID;

typedef struct {
    float pitch;
    float roll;
    float yaw;
} pid_output_t;

pid_output_t* get_pid_output(void);

void PID_Init(float kp, float ki, float kd, float integral_limit, float output_limit);

void PID_Init_Yaw(float kp, float ki, float kd, float integral_limit, float output_limit);

float PID_Update(PID *pid, float setpoint, float measured);
 
void PID_Reset();

void update_PID(target_t* target, attitude_t* att);
#endif
