#include "i2c_isr.h"

void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C2)
    {
        measure_start_tick = HAL_GetTick();
        aht20_status = SEND_MEASURE_COMMAND_FINISH;
    }
}

void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C2)
    {
        aht20_status = READ_DATA_FINISH;
    }
}
