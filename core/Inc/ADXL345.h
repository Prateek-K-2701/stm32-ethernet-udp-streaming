/*
 * ADXL345.h
 *
 *  Created on: Sep 2, 2025
 *      Author: Prateek
 */

#ifndef INC_ADXL345_H_
#define INC_ADXL345_H_

uint8_t readdeviceid(void);
uint8_t adxl_read_power_ctl(void);
void adxl_init (void);
int16_t readxaxisdata(void);
int16_t readyaxisdata(void);
int16_t readzaxisdata(void);
float ADXL345_ConvertToG(int16_t raw_value);

#endif /* INC_ADXL345_H_ */
