#include "start_task.h"

// FreeRTOS
#include "FreeRTOS.h"
#include "task.h"

// 引入所有业务逻辑模块的头文件
#include "motor.h"
#include "communication.h"
// #include "serial_plot.h" // 如果有的话

// 引入所有任务调度模块的头文件
#include "motor_task.h"
#include "communication_task.h"
// #include "serial_plot_task.h"

// =================================================================
//                  全局业务对象定义
// =================================================================
// 将所有核心业务对象在此处集中定义，明确其所有权
TargetController g_target_controller;
Communication    g_communication;
Target_State_t   g_target_state;
// Class_Serialplot g_serialplot; // 如果有的话


// =================================================================
//                  任务创建与初始化
// =================================================================

// 堆栈大小和优先级定义 (可根据需要调整)
#define Normal_Stack_Size     256
#define Large_Stack_Size      512
#define PriorityLow           2
#define PriorityNormal        4
#define PriorityRealtime      8

/**
* @brief 在main函数中被调用，用于在启动RTOS前初始化所有应用模块
*/
void System_Resource_Init(void)
{
    // 在此处集中调用所有业务模块的初始化函数
    // 确保在任务开始前，所有资源都已准备就绪
    g_target_controller.init();
    g_communication.init();
    // g_serialplot.init();
}

/**
* @brief 用户任务启动函数
* @note  在这里集中创建所有应用任务
*/
void Task_start(void) 
{
    
    // 1. 创建电机控制任务 (最高优先级)
    xTaskCreate(motor_task, "motor_control", Large_Stack_Size, NULL, PriorityRealtime, NULL);

    // 2. 创建通信任务 (普通优先级)
    //xTaskCreate(communication_task, "communication", Normal_Stack_Size, NULL, PriorityNormal, NULL);

    // 3. 创建串口绘图任务 (可选，最低优先级)
    // xTaskCreate(serial_plot_task, "serial_plot", Normal_Stack_Size, NULL, PriorityLow, NULL);
}

