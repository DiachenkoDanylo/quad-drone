#ifndef TARGET_H
#define TARGET_H

#include "rc.h"
#include <stdint.h>

typedef struct {
    float pitch;      // deg
    float roll;       // deg
    float yaw_rate;   // deg/s
    float throttle;   // 0..1
} target_t;

void init_target();
void target_update_from_rc(const rc_input_t *rc);
target_t* get_target_data();
#endif
