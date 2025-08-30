#include "communication_task.h"
#include "communication.h"
#include "FreeRTOS.h"
#include "task.h"

// 使用 'extern' 关键字来链接在 start_task.cpp 中定义的全局通信模块对象
extern Communication g_communication;

/**
  * @brief          通信任务
  * @description    此任务只负责调度Communication模块的运行。
  */
void communication_task(void *pvParameters)
{
    // 初始化已在 System_Resource_Init 中完成，任务启动后直接进入循环

    while (true)
    {
        // 调用模块的核心运行函数
        // 此函数内部会因等待消息队列而阻塞，从而让出CPU
        g_communication.run();
    }
}


