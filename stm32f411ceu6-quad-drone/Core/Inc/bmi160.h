#ifndef BMI160_H
#define BMI160_H

#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_spi.h"

//registers bmi160
#define BMI160_REG_CHIP_ID   0x00
#define BMI160_REG_CMD       0x7E
#define BMI160_REG_ACC_DATA  0x12
#define BMI160_REG_GYR_DATA  0x0C
#define BMI160_REG_ACC_CONF  0x40
#define BMI160_REG_ACC_RANGE 0x41
#define BMI160_REG_GYR_CONF  0x42
#define BMI160_REG_GYR_RANGE 0x43

//commands
#define BMI160_CMD_ACC_NORMAL 0x11
#define BMI160_CMD_GYR_NORMAL 0x15

//chip id
#define BMI160_CHIP_ID     0xD1

//cs pin

//coefficient
// acc +-2g -> 16384 LSB/g
#define BMI160_ACC_SENSITIVITY 16384.0f
//gyro +- 250 * /s -> 131.2 LSB/* /s
#define BMI160_GYR_SENSITIVITY 131.2f

typedef struct {
// raw data
    int16_t acc_x_raw, acc_y_raw, acc_z_raw;
    int16_t gyr_x_raw, gyr_y_raw, gyr_z_raw;
// real values 
    float acc_x, acc_y, acc_z;
    float gyr_x, gyr_y, gyr_z;
} BMI160_Data_t;

typedef struct {
     // calibration data
     float gyr_x_offset;
     float gyr_y_offset;
     float gyr_z_offset;
     float acc_x_offset;
     float acc_y_offset;
     float acc_z_offset;
} BMI160_Calib_t;

//public func
void CS_Low(void);
void CS_High(void);
uint8_t BMI160_Init(SPI_HandleTypeDef *hspi);
void BMI160_Read();
uint8_t BMI160_ReadReg(uint8_t reg);
void bmi160_read(uint8_t reg, uint8_t *data, uint16_t len);
BMI160_Data_t* BMI160_GetData(void);
BMI160_Calib_t* BMI160_GetCalib(void);
void BMI160_Calibrate(uint16_t samples);
void BMI160_ReadCalibrated();
#endif

