#include "aht20.h"
#include "log.h"
#include "i2c_isr.h"

static I2C_HandleTypeDef *aht20_hi2c = NULL;

#define AHT20_I2C_ADDRESS (0x38 << 1)

aht20_data_t aht20_data;                                // 全局温湿度数据
volatile aht20_status_t aht20_status = READ_DATA_INIT;  // AHT20状态
uint8_t read_buffer[6];                                 // DMA接收缓冲区
volatile uint32_t measure_start_tick = 0;               // 测量开始时间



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


/* 发送测量命令 */
void aht20_send_measure(void)
{
    static uint8_t measure_cmd[3] = {0xAC, 0x33, 0x00};
    if (HAL_I2C_Master_Transmit_DMA(aht20_hi2c, AHT20_I2C_ADDRESS, measure_cmd, 3) != HAL_OK)
    {
        LOG_DEBUG("aht20_send_measure failed");
        return;
    }
    aht20_status = SEND_MEASURE_COMMAND_ING;
}
/* 读取数据 */
void aht20_receive_data(void)
{
    if (HAL_I2C_Master_Receive_DMA(aht20_hi2c, AHT20_I2C_ADDRESS, read_buffer, 6) != HAL_OK)
    {
        LOG_DEBUG("aht20_receive_data failed");
        return;
    }
    aht20_status = READ_DATA_ING;
}
/* 解析数据 */
void aht20_data_parse(void)
{
    if ((read_buffer[5] & 0x80) == 0x00)
    {
        float humidity = (((uint32_t)read_buffer[1] << 12) | ((uint32_t)read_buffer[2] << 4) | ((uint32_t)read_buffer[3] >> 4));
        float temperature = ((((uint32_t)read_buffer[3] & 0x0F) << 16) | ((uint32_t)read_buffer[4] << 8) | ((uint32_t)read_buffer[5]));
        aht20_data.humidity = (humidity * 100.0f) / (1 << 20);
        aht20_data.temperature = (temperature / (1 << 20)) * 200.0f - 50.0f;
        aht20_status = PARSE_DATA_FINISH;
    }
    else
        aht20_status = READ_DATA_INIT;

}
/* 启动任务接口 */
void aht20_start(void)
{
    if (aht20_status == READ_DATA_INIT)
    {
        aht20_send_measure();
    }
    else if (aht20_status == SEND_MEASURE_COMMAND_FINISH)
    {
        if (HAL_GetTick() - measure_start_tick >= 75)
        {
            aht20_status = WAIT_READ_DATA;
        }
    }
    else if (aht20_status == WAIT_READ_DATA)
    {
        aht20_receive_data();
    }
    else if (aht20_status == READ_DATA_FINISH)
    {
        aht20_data_parse();
    }
    else if (aht20_status == PARSE_DATA_FINISH)
    {
        aht20_status = READ_DATA_INIT;
        LOG_DEBUG("湿度(humidity): %.2f, 温度(temperature): %.2fC", aht20_data.humidity, aht20_data.temperature);
        HAL_Delay(1000);
    }
}
