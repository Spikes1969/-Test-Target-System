#include "bsp_time.h"
//#include "tim.h" // 包含由CubeMX生成的tim.h, 以使用htim6句柄

/**
  * @brief          启动作为系统心跳的定时器
  * @param          无
  * @retval         无
  * @description    此函数会启动TIM6的基础中断模式, 使其每1ms触发一次回调
  */
//void bsp_tim_start_heartbeat(void)
//{
//    // HAL_TIM_Base_Start_IT会启动定时器, 并使能其中断
//    // TIM6的相关参数已在CubeMX生成的MX_TIM6_Init()函数中配置好
//    HAL_TIM_Base_Start_IT(&htim6);
//}
