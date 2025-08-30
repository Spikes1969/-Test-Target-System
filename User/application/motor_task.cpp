#include "motor_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "motor.h" 

// 使用 'extern' 关键字来链接在 start_task.cpp 中定义的全局业务控制器对象
extern TargetController g_target_controller;

/**
  * @brief          电机控制任务
  * @description    此任务只负责以1kHz的精确频率，调度TargetController模块的运行。
  */
void motor_task(void *pvParameters)
{
    // 初始化已在 System_Resource_Init 中完成，任务启动后直接进入循环
    
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(1);

    while (true)
    {
        // 调用业务逻辑层的核心运行函数
        g_target_controller.run();
        
        // 等待下一个精确的周期时刻
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}


