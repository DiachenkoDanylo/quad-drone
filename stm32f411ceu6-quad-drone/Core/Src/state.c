#include "state.h"
#include "bmi160.h"
#include "stm32f4xx_hal.h"
#include "stdio.h"
#include "madgwick.h"


static drone_state_t state  = {0};
static int timer = 0;

void init_state()
{
    state.ready_flag = 0;
    state.arm_flag = 0;
    state.calibration_flag = 0;
    state.last_command = 0;
};

static void check_state()
{
    if(state.arm_flag == 1 && state.calibration_flag == 1)
    {
        state.ready_flag = 1;
    }
    if(state.arm_flag == 0){
        state.ready_flag = 0; 
    }
}

drone_state_t* get_state(){
    return &state;
};

int8_t* get_state_ready()
{
    check_state();
    return &state.ready_flag;
}

void set_arm()
{
    printf("INSIDE ARMING SET\r\n");
    state.arm_flag = 1; 
}

void set_calibration()
{
    BMI160_Calibrate(1000);
    for(int i = 0; i < 2500; i++){
      BMI160_ReadCalibrated();
      Madgwick_Update_From_BMI160();
      HAL_Delay(2);
    }
    state.calibration_flag = 1;
    printf("INSIDE CALIBRATION SET\r\n");
}

void disarm()
{
    state.arm_flag = 0;
    state.ready_flag = 0;
}

void process_state()
{
    //printf(" last CMD: %d\r\n",state.last_command);
    if(state.last_command  == 2)
    {
        set_arm();
        state.last_command = 0;
    }
    if(state.last_command == 4)
    {
        set_calibration();
        state.last_command = 0; 
    }
    if(state.last_command == 3)
    {
        disarm();
        //state.last_command = 0;
    }
}

void test_arm()
{
    set_arm();
    HAL_Delay(3000);
    set_calibration();
}

