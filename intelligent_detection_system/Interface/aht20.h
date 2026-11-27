#pragma once

#include "i2c.h"



typedef struct aht20_data_t
{
    float temperature; /**< Temperature value in degrees Celsius. */
    float humidity;    /**< Humidity value in percentage. */
} aht20_data_t;

void aht20_init(I2C_HandleTypeDef *hi2c);
void aht20_read_data(aht20_data_t *data);
