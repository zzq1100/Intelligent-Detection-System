#pragma once

#include "i2c.h"
#include "aht20.h"

extern volatile aht20_status_t aht20_status;
extern volatile uint32_t measure_start_tick;

void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c);

void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c);
