#include "aht20.h"
#include "log.h"

static I2C_HandleTypeDef *aht20_hi2c = NULL;

#define AHT20_I2C_ADDRESS (0x38 << 1)

void aht20_init(I2C_HandleTypeDef *hi2c)
{
    aht20_hi2c = hi2c;
    HAL_Delay(40); // Wait for sensor to power up
    uint8_t state_cmd = 0x71;
    if (HAL_I2C_Master_Transmit(aht20_hi2c, AHT20_I2C_ADDRESS, &state_cmd, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        LOG_DEBUG("AHT20 send command failed");
        return;
    }
    uint8_t state = 0;
    if (HAL_I2C_Master_Receive(aht20_hi2c, AHT20_I2C_ADDRESS, &state, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        LOG_DEBUG("AHT20 receive state failed");
        return;
    }

    if ((state & 0x08) == 0x00)
    {
        uint8_t aht20_init_cmd[3] = {0xBE, 0x08, 0x00};
        if (HAL_I2C_Master_Transmit(aht20_hi2c, AHT20_I2C_ADDRESS, aht20_init_cmd, 3, HAL_MAX_DELAY) != HAL_OK)
        {
            LOG_DEBUG("AHT20 send initialization command failed");
            return;
        }
    }
}
void aht20_read_data(aht20_data_t *data)
{
    uint8_t measure_cmd[3] = {0xAC, 0x33, 0x00};
    if (HAL_I2C_Master_Transmit(aht20_hi2c, AHT20_I2C_ADDRESS, measure_cmd, 3, HAL_MAX_DELAY) != HAL_OK)
    {
        LOG_DEBUG("AHT20 send measure command failed");
        return;
    }

    HAL_Delay(75);

    uint8_t receive_buffer[6] = {0};
    if (HAL_I2C_Master_Receive(aht20_hi2c, AHT20_I2C_ADDRESS, receive_buffer, 6, HAL_MAX_DELAY) != HAL_OK)
    {
        LOG_DEBUG("AHT20 receive data failed");
        return;
    }
    if ((receive_buffer[5] & 0x80) == 0x00)
    {
        float humidity = (((uint32_t)receive_buffer[1] << 12) | ((uint32_t)receive_buffer[2] << 4) | ((uint32_t)receive_buffer[3] >> 4));
        float temperature = ((((uint32_t)receive_buffer[3] & 0x0F) << 16) | ((uint32_t)receive_buffer[4] << 8) | ((uint32_t)receive_buffer[5]));
        data->humidity = (humidity * 100.0f) / (1 << 20);
        data->temperature = (temperature / (1 << 20)) * 200.0f - 50.0f;
    }
}
