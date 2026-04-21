/*
 * ADXL345.c
 *
 *  Created on: Aug 31, 2025
 *      Author: Prateek
 */


#include "stm32f7xx_hal.h"
#include "stm32f7xx_hal_i2c.h"
#include "ADXL345.h"
//#include "i2c.h"  // Include your I2C HAL header file
extern I2C_HandleTypeDef hi2c2;   // declare it as extern

#define ADXL345_I2C_ADDR  (0x53 << 1)  // ADXL345 I2C address (7-bit shifted for HAL)
#define ADXL345_REG_POWER_CTL  0x2D
#define ADXL345_REG_DATA_FORMAT 0x31
#define ADXL345_REG_DATAX0      0x32
#define ADXL345_REG_DATAX1      0x33
#define ADXL345_REG_DATAY0      0x34
#define ADXL345_REG_DATAY1      0x35
#define ADXL345_REG_DATAZ0      0x36
#define ADXL345_REG_DATAZ1      0x37
#define ADXL345_DEVID_REG       0x00

uint8_t data_format_val = 0;   // To store read-back value
uint8_t power_ctl_val = 0;     // To store read-back value

uint8_t readdeviceid(void)
{
    uint8_t devid = 0;
    HAL_I2C_Mem_Read(&hi2c2, ADXL345_I2C_ADDR, ADXL345_DEVID_REG, I2C_MEMADD_SIZE_8BIT, &devid, 1, 100);
    return devid;
}

float ADXL345_ConvertToG(int16_t raw_value)
{
    // In ±2g mode, each LSB = 4 mg = 0.004 g (as per ADXL345 datasheet)
    // raw_value is a signed 16-bit number
    return (float)raw_value * 0.004f;
}

void adxl_init (void){
	 uint8_t data = 0;


	    // Configure DATA_FORMAT register for ±2g, FULL_RES = 1
	    data = 0x08;
	    HAL_I2C_Mem_Write(&hi2c2, ADXL345_I2C_ADDR, ADXL345_REG_DATA_FORMAT,I2C_MEMADD_SIZE_8BIT, &data, 1, 100);

	    // Put device into measurement mode
	    data = 0x08;
	    HAL_I2C_Mem_Write(&hi2c2, ADXL345_I2C_ADDR, ADXL345_REG_POWER_CTL, I2C_MEMADD_SIZE_8BIT, &data, 1, 100);

	    HAL_Delay(10);

}

uint8_t adxl_read_power_ctl(void)
{
    uint8_t power_val = 0;
    HAL_I2C_Mem_Read(&hi2c2, ADXL345_I2C_ADDR, ADXL345_REG_POWER_CTL, I2C_MEMADD_SIZE_8BIT, &power_val, 1, 100);
    return power_val;  // You can watch this in debugger
}

int16_t readxaxisdata(void) {
	  uint8_t x0 = 0, x1 = 0;
	    HAL_I2C_Mem_Read(&hi2c2, ADXL345_I2C_ADDR, ADXL345_REG_DATAX0, I2C_MEMADD_SIZE_8BIT, &x0, 1, 100);
	    HAL_I2C_Mem_Read(&hi2c2, ADXL345_I2C_ADDR, ADXL345_REG_DATAX1, I2C_MEMADD_SIZE_8BIT, &x1, 1, 100);
	    return (int16_t)((x1 << 8) | x0);  // signed 16-bit value
}

int16_t readyaxisdata(void) {
    uint8_t y0 = 0, y1 = 0;
    HAL_I2C_Mem_Read(&hi2c2, ADXL345_I2C_ADDR, ADXL345_REG_DATAY0, I2C_MEMADD_SIZE_8BIT, &y0, 1, 100);
    HAL_I2C_Mem_Read(&hi2c2, ADXL345_I2C_ADDR, ADXL345_REG_DATAY1, I2C_MEMADD_SIZE_8BIT, &y1, 1, 100);
    int16_t y_data = ((int)y1 << 8) | y0;
    return y_data;
}

int16_t readzaxisdata(void) {
    uint8_t z0 = 0, z1 = 0;
    HAL_I2C_Mem_Read(&hi2c2, ADXL345_I2C_ADDR, ADXL345_REG_DATAZ0, I2C_MEMADD_SIZE_8BIT, &z0, 1, 100);
    HAL_I2C_Mem_Read(&hi2c2, ADXL345_I2C_ADDR, ADXL345_REG_DATAZ1, I2C_MEMADD_SIZE_8BIT, &z1, 1, 100);
    int16_t z_data = ((int16_t)z1 << 8) | z0;
    return z_data;
}
