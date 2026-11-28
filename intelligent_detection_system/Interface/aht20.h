#pragma once

#include "i2c.h"



typedef struct aht20_data_t
{
    float temperature; /**< Temperature value in degrees Celsius. */
    float humidity;    /**< Humidity value in percentage. */
} aht20_data_t;

typedef enum
{
    READ_DATA_INIT,
    SEND_MEASURE_COMMAND_ING,
    SEND_MEASURE_COMMAND_FINISH,
    WAIT_READ_DATA,
    READ_DATA_ING,
    READ_DATA_FINISH,
    PARSE_DATA_FINISH
} aht20_status_t;

/*
 * @brief AHT20 init
*/
void aht20_init(I2C_HandleTypeDef *hi2c);
/*
 * @brief AHT20 read data
*/
void aht20_read_data(aht20_data_t *data);
/* 发送测量命令 */
void aht20_send_measure(void);
/* 读取数据 */
void aht20_receive_data(void);
/* 解析数据 */
void aht20_data_parse(void);
/* 启动任务接口 */
void aht20_start(void);

