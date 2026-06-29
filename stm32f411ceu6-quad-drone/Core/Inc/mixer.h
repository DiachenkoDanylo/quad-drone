#ifndef MIXER_H
#define MIXER_H

#include "pid.h"
#include "target.h"
#include <stdint.h>

typedef struct {
    float m1;
    float m2;
    float m3;
    float m4;
} motor_output_t;

/* pitch/roll/yaw corrections + throttle */
void mixer_compute(target_t* targ, 
                   pid_output_t* pid,
                   motor_output_t *out);


#endif
