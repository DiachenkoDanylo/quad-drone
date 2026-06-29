#include "mixer.h"
#include "pid.h"
#include "stm32f4xx_hal.h"
#include "target.h"
#include <stdio.h>

#define clamp(x, min, max) ((x) < (min) ? (min) :((x) > (max) ? (max) : (x)))
#define TRIM_CW 0.07f
#define TRIM_CCW 0.07f

static int timer = 0;
static float idle =  0.2f;

void mixer_compute(target_t* targ,
        pid_output_t* pid,
        motor_output_t* out)
{
    if (!out) return;
    
    float k = 0.4f;   // 0.2–0.4 норм
    float trim_cw = targ->throttle * TRIM_CW;
    float trim_ccw = targ->throttle * TRIM_CCW;
    float max_delta = 0.2f + trim_cw;
    float base_max = 1.0f - max_delta;
    float base_raw = idle + targ->throttle * (1.0f - idle);
    float base = clamp(base_raw, 0.1f, base_max);
    float pitch = clamp(pid->pitch * k, -0.3f, 0.3f);
    float roll  = clamp(pid->roll  * k, -0.3f, 0.3f);
    float yaw   = clamp(pid->yaw   * k, -0.2f, 0.2f);
    
    out->m1 = base - pitch + roll + yaw; // - trim_cw;
    out->m2 = base - pitch - roll - yaw; // + trim_ccw;
    out->m3 = base + pitch + roll - yaw; // + trim_ccw;
    out->m4 = base + pitch - roll + yaw; // - trim_cw;
   
    // clamp
    out->m1 = clamp(out->m1, 0.15f, 1.0f);
    out->m2 = clamp(out->m2, 0.15f, 1.0f);
    out->m3 = clamp(out->m3, 0.15f, 1.0f);
    out->m4 = clamp(out->m4, 0.15f, 1.0f);
    
    //if(HAL_GetTick() - timer > 500){
    //    printf("motors m1 :%.1f m2:%.2f m3:%.2f m4:%.2f \r\n", out->m1, out->m2, out->m3, out->m4);
    //    timer = HAL_GetTick(); 
    //}
}
