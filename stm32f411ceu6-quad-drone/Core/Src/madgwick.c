#include "madgwick.h"
#include "math.h"
#include "bmi160.h"
#include "stm32f4xx_hal.h"
#include <stdio.h>

static MadgwickFilter _filter = {0};
static BMI160_Data_t* _data; 
static float dt = 0.002f;
static attitude_t _attitude = {0};
static int timer = 0;

void Madgwick_Init(float beta){
    _filter.w = 1.0f;
    _filter.x = 0.0f;
    _filter.y = 0.0f;
    _filter.z = 0.0f;
    _filter.beta = beta;
    _data = BMI160_GetData();
    printf("MADGWICK INITIALIZED");
}


void Madgwick_Update_From_BMI160(void)
{
    float ax = _data->acc_y;
    float ay = -_data->acc_x;
    float az = _data->acc_z;


    float gx = _data->gyr_y * 0.01745329f; // reg -> rad   
    float gy = -_data->gyr_x * 0.01745329f; // reg -> rad   
    float gz = _data->gyr_z * 0.01745329f; // reg -> rad
  
    Madgwick_Update(gx, gy, gz, ax, ay, az, dt); 
}

void Madgwick_Update(float gx, float gy, float gz,
                     float ax, float ay, float az,
                     float dt)
{
    float w = _filter.w, x = _filter.x, y = _filter.y, z = _filter.z;
    // step 1 - normalization accel
    float norm = sqrtf(ax*ax + ay*ay + az*az);
    if(norm < 0.001f) return; 

    norm = 1.0f / norm;
    ax *= norm; ay *= norm; az *= norm;

    //step 2 gradient descent 
    float vx = 2.0f * (x*z - w*y);
    float vy = 2.0f * (w*x + y*z);
    float vz = w*w - x*x - y*y + z*z;

    //accel & quaternion dispose
    float ex = ay* vz - az*vy;
    float ey = az*vx - ax*vz;
    float ez = ax*vy - ay*vx;

    //step3 correction gyro 
    gx += _filter.beta * ex;
    gy += _filter.beta * ey;
    gz += _filter.beta * ez;
     
    float qw = w;
    float qx = x;
    float qy = y;
    float qz = z;
      
    //step 4 intergration gyro -> updating quaternion
    float half_dt = 0.5f * dt;
    w += (-qx*gx - qy*gy - qz*gz) * half_dt;
    x += ( qw*gx + qy*gz - qz*gy) * half_dt;
    y += ( qw*gy - qx*gz + qz*gx) * half_dt;
    z += ( qw*gz + qx*gy - qy*gx) * half_dt;

    //step 5 normalization quarternion
    norm = sqrtf(w*w + x*x + y*y + z*z);
    if (norm < 0.001f) return;

    norm = 1.0f / norm;

    _filter.w = w * norm;
    _filter.x = x * norm;
    _filter.y = y * norm;
    _filter.z = z * norm;
}

void Madgwick_GetAngles(float *pitch, float *roll, float *yaw)
{
    float w = _filter.w, x = _filter.x, y = _filter.y, z = _filter.z;

    *pitch = asinf( 2.0f * (w*y - z*x)) * 57.2958f;           // °
    *roll  = atan2f(2.0f * (w*x + y*z),
                    1.0f - 2.0f*(x*x + y*y)) * 57.2958f;      // °
    *yaw   = atan2f(2.0f * (w*z + x*y),
                   1.0f - 2.0f*(y*y + z*z)) * 57.2958f;      // °
    if(HAL_GetTick() - timer > 300)
    {    
        printf("pitch : %f  roll: %f  yaw: %f", *pitch, *roll, *yaw);
        timer = HAL_GetTick();
    }
}

void update_attitude()
{
    Madgwick_GetAngles(&_attitude.pitch, &_attitude.roll, &_attitude.yaw);
}

attitude_t* get_madgwick_data()
{
    return &_attitude;
}
