#include "mixer.h"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_tim.h"
#include "motors.h"
#include "stdio.h"

static TIM_HandleTypeDef* _htim;
static int timer = 0;

void init_PWM(TIM_HandleTypeDef *htim)
{
  _htim = htim;
  HAL_TIM_PWM_Start(_htim, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(_htim, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(_htim, TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(_htim, TIM_CHANNEL_4);
};

void apply_motors(motor_output_t* motors)
{
    uint32_t arr = __HAL_TIM_GET_AUTORELOAD(_htim);     // 5249
    uint16_t pwmL1 = (uint16_t)((motors->m1 * arr));
    uint16_t pwmR1 = (uint16_t)((motors->m2 * arr));
    uint16_t pwmL2 = (uint16_t)((motors->m3 * arr));
    uint16_t pwmR2 = (uint16_t)((motors->m4 * arr));
    __HAL_TIM_SET_COMPARE(_htim, TIM_CHANNEL_1, pwmL1);
    __HAL_TIM_SET_COMPARE(_htim, TIM_CHANNEL_2, pwmR1);
    __HAL_TIM_SET_COMPARE(_htim, TIM_CHANNEL_3, pwmL2);
    __HAL_TIM_SET_COMPARE(_htim, TIM_CHANNEL_4, pwmR2);
}

void motors_off(motor_output_t* motors)
{
   // printf("motors OFF");
    __HAL_TIM_SET_COMPARE(_htim, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(_htim, TIM_CHANNEL_2, 0);
    __HAL_TIM_SET_COMPARE(_htim, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(_htim, TIM_CHANNEL_4, 0);
}
