/***************************************************************************//**
  文件: main.c
  作者: Zhengyu https://gzwelink.taobao.com
  版本: V1.0.0
  日期: 20220401
  平台: MINI-F407VET6

*******************************************************************************/
#include <stdio.h>
#include <string.h>
#include "gd32f4xx.h"
#include "gd32f4xx_libopt.h"
#include "systick.h"
#include "usart.h"

// freeRTOS
#include "FreeRTOS.h"
#include "task.h"

// 开始任务优先级
#define START_TASK_PRIO     1
// 开始任务堆栈大小
#define START_STK_SIZE      128
// 任务句柄
TaskHandle_t StartTask_Handler;
void start_task(void *pvParameters);

// LED任务优先级
#define LED_TASK_PRIO       3
// LED任务堆栈大小
#define LED_STK_SIZE        128
// 任务句柄
TaskHandle_t LEDTask_Handler;
void LED_Task(void *pvParameters);

// 串口打印任务优先级
#define PRINT_TASK_PRIO     2
// 串口打印任务堆栈大小
#define PRINT_STK_SIZE      512
// 任务句柄
TaskHandle_t PrintTask_Handler;
void Print_Task(void *pvParameters);

// 芯片型号定义
#define CHIP_MODEL          "GD32F407VET6"

/*!
    \brief      main function
*/
int main(void)
{
    systick_config();
    Debug_USART_Init(115200);
    
    // 创建开始任务
    xTaskCreate((TaskFunction_t)start_task,
                (const char *)"start_task",
                (uint16_t)START_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)START_TASK_PRIO,
                (TaskHandle_t *)&StartTask_Handler);

    vTaskStartScheduler();
}

void start_task(void *pvParameters)
{
    taskENTER_CRITICAL();
    
    // 创建LED任务
    xTaskCreate((TaskFunction_t)LED_Task,
                (const char *)"led_task",
                (uint16_t)LED_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)LED_TASK_PRIO,
                (TaskHandle_t *)&LEDTask_Handler);

    // 创建串口打印任务
    xTaskCreate((TaskFunction_t)Print_Task,
                (const char *)"print_task",
                (uint16_t)PRINT_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)PRINT_TASK_PRIO,
                (TaskHandle_t *)&PrintTask_Handler);

    vTaskDelete(StartTask_Handler);
    taskEXIT_CRITICAL();
}

// LED任务函数 - 实现LED闪烁功能
void LED_Task(void *pvParameters)
{
    while (1)
    {
        gpio_bit_reset(GPIOB, GPIO_PIN_4);  // LED亮
        vTaskDelay(500);
        gpio_bit_set(GPIOB, GPIO_PIN_4);    // LED灭
        vTaskDelay(500);
    }
}

// 串口打印任务函数 - 每2秒打印日期时间和芯片型号
void Print_Task(void *pvParameters)
{
    uint32_t print_count = 0;
    uint32_t hours = 0;
    uint32_t minutes = 0;
    uint32_t seconds = 0;
    uint32_t total_seconds = 0;
    TickType_t current_tick = 0;
    const char *current_date = "2026-03-30";
    
    // 上电初始打印信息
    printf("\r\n");
    printf("===============================================\r\n");
    printf("  GD32F407VET6 FreeRTOS Project Started\r\n");
    printf("===============================================\r\n");
    printf("Chip Model    : %s\r\n", CHIP_MODEL);
    printf("Core Clock    : 168MHz\r\n");
    printf("Flash Size    : 512KB\r\n");
    printf("SRAM Size     : 192KB\r\n");
    printf("USART Config  : PA9(TX), PA10(RX), 115200, 8N1\r\n");
    printf("Crystal       : 8MHz HXTAL\r\n");
    printf("===============================================\r\n\r\n");
    
    while (1)
    {
        // 获取系统运行时间
        current_tick = xTaskGetTickCount();
        total_seconds = current_tick / configTICK_RATE_HZ;
        hours = total_seconds / 3600;
        minutes = (total_seconds % 3600) / 60;
        seconds = total_seconds % 60;
        
        // 打印当前日期时间和芯片型号
        printf("[%04lu] %s %02lu:%02lu:%02lu | Chip: %s | UpTime: %02lu:%02lu:%02lu\r\n", 
               print_count++,
               current_date,
               10 + (hours % 14),      // 从10:00:00开始显示
               minutes,
               seconds,
               CHIP_MODEL,
               hours,
               minutes,
               seconds);
        
        vTaskDelay(2000); // 延时2秒
    }
}
