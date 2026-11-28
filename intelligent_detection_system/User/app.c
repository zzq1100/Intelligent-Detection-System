#include "app.h"
#include "log.h"
#include "aht20.h"

/**
 * @brief Initializes the application.
 */
void app_init(void)
{
    console_init(&huart1);
    aht20_init(&hi2c2);
}
/**
 * @brief Starts the application.
 */
void app_start(void)
{
    // printf("Hello, World!\n");
    // LOG_DEBUG("This is a debug message.");
    aht20_data_t aht20;

    while (1)
    {
        // aht20_read_data(&aht20);
        // printf("湿度(humidity): %.2f, 温度(temperature): %.2fC", aht20.humidity, aht20.temperature);
        // HAL_Delay(1000);
        aht20_start();
    }
}
