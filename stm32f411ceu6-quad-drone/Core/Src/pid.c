#include "pid.h"
#include "bmi160.h"
#include "madgwick.h"
#include "target.h"
#include <stdio.h>

static pid_output_t _out = {0};
static PID _pid_pitch = {0};
static PID _pid_roll = {0};
static PID _pid_yaw = {0};
static float dt = 0.002f;

pid_output_t* get_pid_output()
{
    return &_out;
}

void PID_Init(float kp, float ki, float kd, float integral_limit, 
              float output_limit){
    PID *pids[2] = {&_pid_pitch, &_pid_roll};
    for(int i = 0; i < 2; i++){
        pids[i]->kp = kp;
        pids[i]->ki = ki;
        pids[i]->kd = kd;
        pids[i]->integral = 0.0f;
        pids[i]->prev_error = 0.0f;
        pids[i]->integral_limit = integral_limit;
        pids[i]->output_limit = output_limit;
    }
    printf("PID INITIALIZED");
}

void PID_Init_Yaw(float kp, float ki, float kd, float integral_limit, float output_limit)
{
    _pid_yaw.kp = kp;
    _pid_yaw.ki = ki;
    _pid_yaw.kd = kd;
    _pid_yaw.integral = 0.0f;
    _pid_yaw.prev_error = 0.0f;
    _pid_yaw.integral_limit = integral_limit;
    _pid_yaw.output_limit = output_limit;
}

float PID_Update(PID *pid, float setpoint, float measured){
    float error = setpoint - measured;

    // P
    float p_term = pid->kp * error;

    // I with anti -windup clamp
    pid->integral += error * dt;
    if(pid->integral > pid->integral_limit){
        pid->integral = pid->integral_limit;
    }else if(pid->integral < -pid->integral_limit){
        pid->integral = -pid->integral_limit;
    }
    float i_term = pid->ki * pid->integral;

    // D
    float d_term = pid->kd * (error - pid->prev_error) / dt;
    pid->prev_error = error;
   
    // summ + clamp
    float output = p_term + i_term + d_term;
    if(output > pid->output_limit){
        output = pid->output_limit;
    }else if(output< -pid->output_limit){
        output = -pid->output_limit;
    }
    return output;
}

void update_PID(target_t* target, attitude_t* att)
{
    _out.pitch = PID_Update(&_pid_pitch, target->pitch, att->pitch);
    _out.roll = PID_Update(&_pid_roll, target->roll, att->roll);
    _out.yaw = PID_Update(&_pid_yaw, target->yaw_rate, BMI160_GetData()->gyr_z);
}

void PID_Reset(){
    _pid_pitch.integral = 0.0f;
    _pid_pitch.prev_error = 0.0f;
    _pid_roll.integral = 0.0f;
    _pid_roll.prev_error = 0.0f;
    _pid_yaw.integral = 0.0f;
    _pid_yaw.prev_error = 0.0f;
}

