#pragma once

#include <string.h>
#include <stdio.h>

#define LOG_ENABLE 1 /* Set to 1 to enable logging, 0 to disable logging */


#if (LOG_ENABLE == 1)

#define _FILE_NAME (strrchr(__FILE__, '\\') ? strrchr(__FILE__, '\\') + 1 : __FILE__)
#define FILE_NAME (strrchr(_FILE_NAME, '/') ? strrchr(_FILE_NAME, '/') + 1 : _FILE_NAME)

#define LOG_DEBUG(format, ...) \
    printf("[%s][%d] " format "\r\n", FILE_NAME, __LINE__, ##__VA_ARGS__)

#endif
