#ifndef START_TASK_H
#define START_TASK_H

#ifdef  __cplusplus
extern "C" {
#endif

// 在main.c中调用的全局初始化函数
void System_Resource_Init(void);

// 在main.c中调用的任务启动函数
void Task_start(void);

#ifdef  __cplusplus
}
#endif

#endif // START_TASK_H


