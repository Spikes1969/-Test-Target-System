// bsp_fdcan.h
#ifndef BSP_FDCAN_H
#define BSP_FDCAN_H

#include "main.h"
#include "struct_typedef.h" // 这个文件包含了 motor_measure_t 的定义

//  ================================================================
//                 电机CAN ID 统一定义区
//  ================================================================
// --- M3508 电机  ---
#define M3508_MOTOR_ID              1
#define M3508_FEEDBACK_ID           (0x200 + M3508_MOTOR_ID) // 反馈ID: 0x201
#define M3508_CONTROL_GROUP_ID      0x200                    // 控制ID 1-4 的组ID

// --- GM6020 电机 ---
// 在这里修改GM6020的物理拨码ID
#define GM6020_MOTOR_ID             1  // 示例：ID改为了 2
#define GM6020_FEEDBACK_ID          (0x204 + GM6020_MOTOR_ID) // 反馈ID: 0x206
#define GM6020_CONTROL_GROUP_ID     0x1FF                    // 控制ID 1-4 的组ID

// extern "C" 结构，用于C/C++混合编程
#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief          FDCAN总线初始化
  * @description    配置FDCAN1和FDCAN2的滤波器，并启动外设和接收中断
  */
void bsp_can_init(void);


/**
  * @brief          发送电流指令给M3508电机
  * @param[in]      current_1:  ID为1的电机1目标电流，范围 -16834~0~16834
  * @param[in]      current_2:  ID为2的电机2目标电流
  * @param[in]      current_3:  ID为3的电机3目标电流
  * @param[in]      current_4:  ID为4的电机4目标电流
  * @description    将电流值打包成ID为0x200的CAN报文并通过FDCAN1发送
  */
void can_send_m3508_current(int16_t current_1, int16_t current_2, int16_t current_3, int16_t current_4);

/**
  * @brief          发送控制指令给GM6020电机
  * @param[in]      voltage_1: ID为1的GM6020电机的目标电压, 范围 -25000 ~ 25000
  * @param[in]      voltage_2: ID为2的GM6020电机的目标电压
  * @param[in]      voltage_3: ID为3的GM6020电机的目标电压
  * @param[in]      voltage_4: ID为4的GM6020电机的目标电压
  * @description    将电压值打包成ID为0x1FF的CAN报文并通过FDCAN2发送
  */

void can_send_gm6020_voltage(int16_t voltage_1, int16_t voltage_2, int16_t voltage_3, int16_t voltage_4);

/**
  * @brief          获取M3508和GM6020电机反馈数据结构体的指针
  * @retval         指向存储电机数据的静态结构体的常量指针
  * @description    上层模块通过此函数安全地获取最新的电机数据
  */
const motor_measure_t* get_m3508_motor_measure_point(void); 

const motor_measure_t* get_gm6020_motor_measure_point(void);


#ifdef __cplusplus
}
#endif

#endif // BSP_FDCAN_H

