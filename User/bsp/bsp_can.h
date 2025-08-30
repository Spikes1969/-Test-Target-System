#ifndef BSP_CAN_H
#define BSP_CAN_H


#include "main.h"
#include "struct_typedef.h"

// extern "C" 结构，用于C/C++混合编程
// 它告诉C++编译器，大括号内的函数是C语言函数，请使用C语言的规则来链接它们
#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief          CAN总线初始化
  * @description    配置CAN1的滤波器，并启动CAN外设和接收中断
  */
void bsp_can_init(void);

/**
  * @brief          发送控制指令给GM6020电机
  * @param[in]      voltage_1: ID为1的GM6020电机的目标电压, 范围 -25000 ~ 25000
  * @param[in]      voltage_2: ID为2的GM6020电机的目标电压
  * @param[in]      voltage_3: ID为3的GM6020电机的目标电压
  * @param[in]      voltage_4: ID为4的GM6020电机的目标电压
  * @description    将电压值打包成ID为0x1FF的CAN报文并发送
  */
void can_send_gm6020_voltage(int16_t voltage_1, int16_t voltage_2, int16_t voltage_3, int16_t voltage_4);

/**
  * @brief          获取GM6020电机反馈数据结构体的指针
  * @retval         指向存储电机数据的静态结构体的常量指针
  * @description    上层模块通过此函数安全地获取最新的电机数据
  */
const motor_measure_t* get_gm6020_motor_measure_point(void);


#ifdef __cplusplus
}
#endif

#endif // BSP_CAN_H
