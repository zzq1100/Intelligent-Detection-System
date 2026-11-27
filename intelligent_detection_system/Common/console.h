#pragma once

#include <stdio.h>
#include "usart.h"

/**
 * @brief Initializes the console with the specified UART handle.
 * @param husart: Pointer to the UART handle to be used for console I/O.
 */
void console_init(UART_HandleTypeDef *husart);
