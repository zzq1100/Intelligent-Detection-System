#include "console.h"

static UART_HandleTypeDef *console_huart = NULL;


/**
 * @brief Initializes the console with the specified UART handle.
 * @param husart: Pointer to the UART handle to be used for console I/O.
 */
void console_init(UART_HandleTypeDef *husart)
{
    console_huart = husart;
}

int fputc(int ch, FILE *fp)
{
    UNUSED(fp);
    if (NULL != console_huart)
    {
        if (HAL_UART_Transmit(console_huart, (uint8_t *)&ch, 1, HAL_MAX_DELAY) == HAL_OK)
        {
            return ch;
        }
        return EOF;
    }
    else
        return EOF;
}

int fgetc(FILE *fp)
{
    UNUSED(fp);
    if (NULL != console_huart)
    {
        uint8_t ch;
        while (1)
        {
            if (HAL_UART_Receive(console_huart, &ch, 1, HAL_MAX_DELAY) != HAL_OK)
            {
                return EOF;
            }
            // 读取成功了一个字符
            if (ch != '\r')
            {
                return (int)ch;
            }
        }
    }
    else
        return EOF;
}

