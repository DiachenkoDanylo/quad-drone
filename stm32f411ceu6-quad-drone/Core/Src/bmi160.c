#include "bmi160.h"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_def.h"
#include "stm32f4xx_hal_gpio.h"
#include "stm32f4xx_hal_spi.h"
#include <stdio.h>
#include "main.h"


static SPI_HandleTypeDef *_hspi;
static BMI160_Data_t _data = {0};
static BMI160_Calib_t _calib = {0};
static int timer = 0;

BMI160_Data_t* BMI160_GetData(void) 
{
   return &_data;
}

BMI160_Calib_t* BMI160_GetCalib(void)
{
   return &_calib;
}

//cs helpers   -----------------
inline void CS_Low(void)
{
    HAL_GPIO_WritePin(BM_160CS_GPIO_Port, BM_160CS_Pin, GPIO_PIN_RESET);
}
inline void CS_High(void)
{
    HAL_GPIO_WritePin(BM_160CS_GPIO_Port, BM_160CS_Pin, GPIO_PIN_SET);
}

//low-level SPI operations
static void BMI160_WriteReg(uint8_t reg, uint8_t value)
{
    uint8_t buf[2] = { reg & 0x7F, value }; // MSB=0 Writing
    CS_Low();
    HAL_SPI_Transmit(_hspi, buf, 2, HAL_MAX_DELAY);
    CS_High();
}

void bmi160_read(uint8_t reg, uint8_t *data, uint16_t len)
{
    uint8_t addr = reg | 0x80;
    CS_Low();
    HAL_SPI_Transmit(_hspi, &addr, 1, 100);
    HAL_SPI_Receive(_hspi, data, len, 100);
    CS_High();    
}

 uint8_t BMI160_ReadReg(uint8_t reg)
{
    uint8_t tx[2];
    uint8_t rx[2];

    tx[0] = reg | 0x80;
    tx[1] = 0x00;
    CS_Low();
    HAL_SPI_TransmitReceive(_hspi, tx, rx, 2, HAL_MAX_DELAY);
    CS_High();
    return rx[1];
}

static void BMI160_ReadRegs(uint8_t reg, uint8_t *buf, uint16_t len)
{
    uint8_t tx = reg | 0x80;
    CS_Low();
    HAL_SPI_Transmit(_hspi, &tx, 1, HAL_MAX_DELAY);
    HAL_SPI_Receive(_hspi, buf, len, HAL_MAX_DELAY);
    CS_High();
}

//init ----------------

uint8_t BMI160_Init(SPI_HandleTypeDef *hspi)
{
    _hspi = hspi;
    CS_High();
    HAL_Delay(10);
    CS_Low();
    HAL_Delay(1);
    CS_High();
    //BMI160 needs delay after power up  start
    HAL_Delay(10);
   
    uint8_t dummy_tx[2] = { 0x80, 0x00};
    uint8_t dummy_rx[2] = { 0x00, 0x00};
    
    CS_Low();
    HAL_SPI_TransmitReceive(_hspi, dummy_tx, dummy_rx, 2, 100);
    CS_High();
    HAL_Delay(10);

    //check CHIP ID
    uint8_t chip_id = BMI160_ReadReg(BMI160_REG_CHIP_ID);
    
    printf("dummy rx: Ox%02X 0x%02X\r\n", dummy_rx[0], dummy_rx[1]);
    printf("chip id : 0x%02X\r\n", chip_id);
    
    if(chip_id != BMI160_CHIP_ID)
    {
        printf("BMI160 chip not found! ID: 0x%02X\r\n", chip_id);
        return 0;    
    }
    printf("BMI found. CHIP ID: 0x%02X\r\n", chip_id);
    
    //wake up acc from sleep state
    BMI160_WriteReg(BMI160_REG_CMD, BMI160_CMD_ACC_NORMAL);
    HAL_Delay(100); //dataheet: delay 3.8ms, with extra
    
    //wake up gyro from sleep state
    BMI160_WriteReg(BMI160_REG_CMD, BMI160_CMD_GYR_NORMAL);
    HAL_Delay(100); //dataheet: delay 80ms, with extra

    // acc : ODR = 1600Hz , bandwidth = normal
    BMI160_WriteReg(BMI160_REG_ACC_CONF, 0x2C);

    //acc range +- 2g
    BMI160_WriteReg(BMI160_REG_ACC_RANGE, 0x03);

    //gyro : ODR = 3200Hz, bandwidth = normal
    BMI160_WriteReg(BMI160_REG_GYR_CONF, 0x2D);

    //gyro range +- 250 * /s
    BMI160_WriteReg(BMI160_REG_GYR_RANGE, 0x03);

    printf("BMI160 init OK\r\n");
    return 1;
}

// reading data
void BMI160_Read(void)
{
    uint8_t buf[12];

    //reading gyro (6bytes from 0x0C)
    BMI160_ReadRegs(BMI160_REG_GYR_DATA, buf, 6);
    _data.gyr_x_raw = (int16_t)(buf[1] << 8 | buf[0]);
    _data.gyr_y_raw = (int16_t)(buf[3] << 8 | buf[2]);
    _data.gyr_z_raw = (int16_t)(buf[5] << 8 | buf[4]);

    //reading acc (6 bytes from 0x12)
    BMI160_ReadRegs(BMI160_REG_ACC_DATA, buf, 6);
    _data.acc_x_raw = (int16_t)(buf[1] << 8 | buf[0]);
    _data.acc_y_raw = (int16_t)(buf[3] << 8 | buf[2]);
    _data.acc_z_raw = (int16_t)(buf[5] << 8 | buf[4]);

    //convert to real values 
    _data.acc_x = _data.acc_x_raw / BMI160_ACC_SENSITIVITY;
    _data.acc_y = _data.acc_y_raw / BMI160_ACC_SENSITIVITY;
    _data.acc_z = _data.acc_z_raw / BMI160_ACC_SENSITIVITY;

    _data.gyr_x = _data.gyr_x_raw / BMI160_GYR_SENSITIVITY;
    _data.gyr_y = _data.gyr_y_raw / BMI160_GYR_SENSITIVITY;
    _data.gyr_z = _data.gyr_z_raw / BMI160_GYR_SENSITIVITY;
}

void BMI160_Calibrate(uint16_t samples)
{
    float gx = 0, gy = 0, gz = 0;
    float ax = 0, ay = 0, az = 0;
    
    printf("BMI160 calibrating DONT MOVE!\r\n");

    for(uint16_t i = 0; i < samples; i++)
    {
      BMI160_Read();

      gx += _data.gyr_x;
      gy += _data.gyr_y;
      gz += _data.gyr_z; 
      
      ax += _data.acc_x;
      ay += _data.acc_y; 
      az += _data.acc_z; 
      HAL_Delay(1);
    }

    _calib.gyr_x_offset = gx / samples;
    _calib.gyr_y_offset = gy / samples;
    _calib.gyr_z_offset = gz / samples;
    
    _calib.acc_x_offset = ax / samples;
    _calib.acc_y_offset = ay / samples;
    _calib.acc_z_offset = (az / samples) - 1.0f; //compensate 1g gravity
    
    printf("Calib done: Gyr off: %.3f %3f %3f\r\n",
            _calib.gyr_x_offset,
            _calib.gyr_y_offset,
            _calib.gyr_z_offset);

    printf("Calib done: Acc off: %.3f %3f %3f\r\n",
            _calib.acc_x_offset,
            _calib.acc_y_offset,
            _calib.acc_z_offset);
}

void BMI160_ReadCalibrated()
{
    BMI160_Read();

    _data.gyr_x -= _calib.gyr_x_offset;
    _data.gyr_y -= _calib.gyr_y_offset;
    _data.gyr_z -= _calib.gyr_z_offset;

    _data.acc_x -= _calib.acc_x_offset;
    _data.acc_y -= _calib.acc_y_offset;
    _data.acc_z -= _calib.acc_z_offset;
    //if(HAL_GetTick() - timer > 500){
    //    timer = HAL_GetTick();
    //    printf("gx %.1f gy %.1f gz %.1f\r\n", _data.gyr_x, _data.gyr_y, _data.gyr_z);
    //}
}
