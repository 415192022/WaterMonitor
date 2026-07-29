#ifndef __DEBUG_H
#define __DEBUG_H

#include "bsp_usart1.h"
#include "stdarg.h"
#include "string.h"

// 调试开关：定义此宏以启用调试输出功能
#define WATER_DEBUG

// 如果定义了WATER_DEBUG则启用调试功能
#ifdef WATER_DEBUG

// 调试相关配置参数
#define NUM 10

// 文件名提取宏说明：
// User\main.c  => main.c
// strstr 用于查找子串位置
// strchr 用于查找字符首次出现的位置 => 找到'\'后指针+1跳过路径部分
// printf("%s",strchr(__FILE__,'\\') + 1 );
//              从__FILE__中查找最后一个'\'符号 => 指针向后移动1位跳过'\'=> 得到纯文件名赋值给FILE_NAME
#define FILE_NAME (strchr(__FILE__, '\\') ? (strchr(__FILE__, '\\') + 1) : __FILE__)

#define debug_init() Debug_Init()
#define debug_printf(format, ...) do { printf("[%s:%d]" format, FILE_NAME, __LINE__, ##__VA_ARGS__); bsp_usart1_flush(); } while(0)
#define debug_println(format, ...) do { printf("[%s:%d]" format "\r\n", FILE_NAME, __LINE__, ##__VA_ARGS__); bsp_usart1_flush(); } while(0)

// 如果没有定义WATER_DEBUG则禁用调试功能
#else
#define NUM 11
// else分支：调试功能全部置空，编译器会优化掉这些空操作不产生任何代码
#define debug_init()
#define debug_printf(format, ...)
#define debug_println(format, ...)
#endif

void Debug_Init(void);

#endif