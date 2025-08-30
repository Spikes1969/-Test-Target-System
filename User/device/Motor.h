#ifndef MOTOR_H
#define MOTOR_H

// =================================================================
// 在这里定义PID参数，方便集中管理和调试
// 格式: {Kp, Ki, Kd, Kf, Max_Iout, Max_Out}
// 注意：这些值需要你根据实际情况进行整定
// =================================================================
// M3508速度环PID参数
#define M3508_SPEED_PID_KP       15.0f   // 速度环 Kp
#define M3508_SPEED_PID_KI       0.05f   // 速度环 Ki
#define M3508_SPEED_PID_KD       0.0f    // 速度环 Kd
#define M3508_SPEED_PID_MAX_IOUT 3000.0f // 速度环 积分输出限幅
#define M3508_SPEED_PID_MAX_OUT  15000.0f// 速度环 总输出限幅 (输出的是电流值)

// GM6020位置环PID参数
#define GM6020_POS_PID_KP         0.015f   // 位置环 Kp
#define GM6020_POS_PID_KI         0.00f   // 位置环 Ki
#define GM6020_POS_PID_KD         0.075f   // 位置环 Kd
#define GM6020_POS_PID_MAX_IOUT   100.0f // 位置环 积分输出限幅
#define GM6020_POS_PID_MAX_OUT    1000.0f// 位置环 总输出限幅 (输出的是期望速度)

#define GM6020_SPEED_PID_KP       70.0f  // 速度环 Kp
#define GM6020_SPEED_PID_KI       2.0f   // 速度环 Ki
#define GM6020_SPEED_PID_KD       10.0f   // 速度环 Kd
#define GM6020_SPEED_PID_MAX_IOUT 5000.0f// 速度环 积分输出限幅
#define GM6020_SPEED_PID_MAX_OUT  25000.0f// 速度环 总输出限幅 (输出的是电压)

#include "pid.h"             // 引入我们前辈的PID算法类
#include "struct_typedef.h"  // 引入我们定义的数据结构


//定义一个专门用于控制M3508电机的类
class M3508_Motor
{
public:
    // 指针，指向由bsp_can层提供的、实时更新的电机反馈数据
    const motor_measure_t *motor_measure;

    // 串级PID控制器实例
    Pid pid_speed;    // 速度环(单环)

    // --- 控制过程中使用的变量 ---
    // 目标值
    fp32 speed_set;   // 目标速度 (单位：rpm)

    // 反馈值
    fp32 speed;       // 电机当前速度 (rpm)

    // 最终输出
    fp32 current_set; // 最终由速度环计算出的、要发送给电机的电流值

    // --- 类的成员函数 ---
    /**
    * @brief 初始化电机对象，包括关联数据指针和初始化PID
    */
    void init(void);

     /**
    * @brief 更新电机对象的PID参数
    * @param[in] speed_pid_param 速度环PID参数数组 {Kp, Ki, Kd, Kf, Max_Iout, Max_Out}
    */
   void update_pid_params(const fp32* speed_pid_param);

    /**
     * @brief 核心控制函数，执行一次串级PID计算
     */
    void speed_control(void);

private: // 私有成员，只能在类内部访问
    /**
     * @brief 初始化PID控制器的参数
     */
    void init_pid_param(void);
};

// 定义一个专门用于控制GM6020的类
class GM6020_Motor
{
public:
    // 指针，指向由bsp_can层提供的、实时更新的电机反馈数据
    const motor_measure_t *motor_measure;

    // 串级PID控制器实例
    //Pid pid_position; // 位置环(外环) 不再需要 移除
    Pid pid_speed;    // 速度环(内环)

    // --- 控制过程中使用的变量 ---
    // 目标值
    fp32 angle_set;   // 目标角度 (单位: ecd, 0-8191)
    fp32 speed_set;   // 目标速度 (单位：rpm，由位置环计算得出)

    // 反馈值
    fp32 angle;       // 电机当前角度 (单位: ecd)
    fp32 speed;       // 电机当前速度 (rpm)

    // 最终输出
    fp32 voltage_set; // 最终由速度环计算出的、要发送给电机的电压值

    // --- 类的成员函数 ---
    /**
     * @brief 初始化电机对象，包括关联数据指针和初始化PID
     */
    void init(void);

     /**
     * @brief 更新电机对象的PID参数
     * @param[in] position_pid_param 位置环PID参数数组 {Kp, Ki, Kd, Kf, Max_Iout, Max_Out}
     * @param[in] speed_pid_param 速度环PID参数数组 {Kp, Ki, Kd, Kf, Max_Iout, Max_Out}
     */
    void update_pid_params(const fp32* position_pid_param, const fp32* speed_pid_param);
    

    /**
     * @brief 核心控制函数，执行一次串级PID计算
     */
    void speed_control(void);
    // void position_speed_control(void); // 已弃用，改为 speed_control()因为实际上不需要位置控制 我们需要的是速度单环

private: // 私有成员，只能在类内部访问
    /**
     * @brief 初始化PID控制器的参数
     */
    void init_pid_param(void);
};

#endif
