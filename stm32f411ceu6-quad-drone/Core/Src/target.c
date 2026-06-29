#include "target.h"
#include <stdio.h>

#define MAX_ANGLE      25.0f
#define MAX_YAW_RATE   120.0f

static target_t _target;

void init_target()
{
    _target.pitch = 0.0f;
    _target.roll = 0.0f,
    _target.yaw_rate = 0.0f;
    _target.throttle = 0.0f;
    printf("TARGET INITIALIZED");
}

static float mapf(int16_t v, float out_min, float out_max)
{
    return ((float)v / 50.0f) * out_max;
}

void target_update_from_rc(const rc_input_t *rc)
{
    //if (!rc || !&_target) return;

    // pitch/roll → angle
    _target.pitch = mapf(rc->ry, -MAX_ANGLE, MAX_ANGLE);
    _target.roll  = mapf(rc->rx, -MAX_ANGLE, MAX_ANGLE);
    
    // yaw → rate
    _target.yaw_rate = mapf(rc->lx, -MAX_YAW_RATE, MAX_YAW_RATE);
    //_target.pitch = 0;
    //_target.roll = 0;
    //_target.yaw_rate = 0;
    //printf(" TARGET tpitch %.1f troll %.1f tyaw %.1f\r\n", _target.pitch, _target.roll, _target.yaw_rate);

    //// throttle → 0..1
    _target.throttle = (rc->ly + 50.0f) / 100.0f;
    //_target.throttle = 0.4f;
    if (_target.throttle < 0)
    { 
        _target.throttle = 0;
    }
    if (_target.throttle > 1)
    {
        _target.throttle = 1;
    }
}

target_t* get_target_data()
{
    return &_target;
}
