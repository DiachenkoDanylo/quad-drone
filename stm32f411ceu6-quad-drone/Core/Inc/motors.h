#ifndef MOTORS_H
#define MOTORS_H

#include "mixer.h"
#include "stm32f4xx_hal.h"

void init_PWM(TIM_HandleTypeDef *htim);
void apply_motors(motor_output_t* motors);
void motors_off(motor_output_t* motors);
#endif
