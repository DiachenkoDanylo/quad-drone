#ifndef MADGWICK_H
#define MADGWICK_H

typedef struct {
    float w, x, y, z; // quaternion
    float beta;       // filter gain (0.1 for drone)
} MadgwickFilter;

typedef struct {
    float pitch;
    float roll;
    float yaw;
} attitude_t;

void Madgwick_Init(float beta);

// general func - every cycle
// gx gy gz - rad/s  ax ay az - normalized
void Madgwick_Update(float gx, float gy, float gz,
                     float ax, float ay, float az,
                     float dt);
void Madgwick_GetAngles(float *pitch, float *roll, float *yaw);
void Madgwick_Update_From_BMI160(void);
void update_attitude();
attitude_t* get_madgwick_data();
#endif
