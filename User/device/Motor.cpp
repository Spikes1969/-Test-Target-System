#include "motor.h"
#include "bsp_fdcan.h"// 引入我们编写的bsp_fdcan层，以获取电机数据



/**
 * @brief 使用默认参数初始化M3508电机对象
 */
void M3508_Motor::init(void)
{
    // 调用私有的PID初始化函数
    this->init_pid_param();
}


/**
 * @brief 初始化PID参数
 */
void M3508_Motor::init_pid_param(void)
{
    // 初始化速度环PID
    const fp32 speed_pid_parm[6] = {M3508_SPEED_PID_KP, M3508_SPEED_PID_KI, M3508_SPEED_PID_KD, 0, M3508_SPEED_PID_MAX_IOUT, M3508_SPEED_PID_MAX_OUT};
    // 关键：将PID的set指针指向我们自己的目标速度变量，ref指针指向反馈速度变量
    pid_speed.init(PID_SPEED, speed_pid_parm, &this->speed, &this->speed_set, 0);
}

/**
 * @brief 更新M3508电机的PID参数
 * @param[in] speed_pid_param 速度环PID参数数组 {Kp, Ki, Kd, Kf, Max_Iout, Max_Out}
 */
void M3508_Motor::update_pid_params(const fp32* speed_pid_param) {
    pid_speed.init(PID_SPEED, speed_pid_param, &this->speed, &this->speed_set, 0);
}

/**
 * @brief 核心控制函数，执行一次单环PID计算
 */
void M3508_Motor::speed_control(void)
{
    // --- 数据更新 ---
    // 通过bsp层提供的接口，获取最新的电机反馈数据
    this->motor_measure = get_m3508_motor_measure_point();
    this->speed = this->motor_measure->speed_rpm;

    // --- PID计算 ---
    // 计算速度环，输出为最终控制电流
    this->current_set = this->pid_speed.pid_calc();
    
}



/**
 * @brief 初始化GM6020电机对象
 */ 
void GM6020_Motor::init(void)
{
    // 调用私有的PID初始化函数
    this->init_pid_param();
}

/**
 * @brief 使用默认参数初始化PID参数
 */
void GM6020_Motor::init_pid_param(void)
{
    // 1. 初始化位置环(外环)PID
    const fp32 position_pid_parm[6] = {GM6020_POS_PID_KP, GM6020_POS_PID_KI, GM6020_POS_PID_KD, 0, GM6020_POS_PID_MAX_IOUT, GM6020_POS_PID_MAX_OUT};
    // 关键：将PID的set指针指向我们自己的目标角度变量，ref指针指向反馈角度变量
    pid_position.init(PID_ANGLE, position_pid_parm, &this->angle, &this->angle_set, 0);

    // 2. 初始化速度环(内环)PID
    const fp32 speed_pid_parm[6] = {GM6020_SPEED_PID_KP, GM6020_SPEED_PID_KI, GM6020_SPEED_PID_KD, 0, GM6020_SPEED_PID_MAX_IOUT, GM6020_SPEED_PID_MAX_OUT};
    // 关键：将PID的set指针指向位置环的输出(speed_set)，ref指针指向反馈速度变量
    pid_speed.init(PID_SPEED, speed_pid_parm, &this->speed, &this->speed_set, 0);
}

/**
 * @brief 更新6020电机的PID参数
 * @param[in] position_pid_param 位置环PID参数数组 {Kp, Ki, Kd, Kf, Max_Iout, Max_Out}
 * @param[in] speed_pid_param 速度环PID参数数组 {Kp, Ki, Kd, Kf, Max_Iout, Max_Out}
 */
void GM6020_Motor::update_pid_params(const fp32* position_pid_param, const fp32* speed_pid_param) {
    pid_position.init(PID_ANGLE, position_pid_param, &this->angle, &this->angle_set, 0);
    pid_speed.init(PID_SPEED, speed_pid_param, &this->speed, &this->speed_set, 0);
}
/**
 * @brief 核心控制函数，执行一次串级PID计算
 */
void GM6020_Motor::position_speed_control(void)
{
    // --- 数据更新 ---
    // 通过bsp层提供的接口，获取最新的电机反馈数据
    this->motor_measure = get_gm6020_motor_measure_point();
    this->angle = this->motor_measure->ecd;
    this->speed = this->motor_measure->speed_rpm;

    // --- 串级PID计算 ---
    // 1. 恢复位置环的计算，它的输出将作为速度环的目标
//    this->speed_set = 70; // 比如，让电机以70rpm的速度旋转
    this->speed_set = this->pid_position.pid_calc(); 

    // 2. 计算速度环，输出为最终控制电压
    this->voltage_set = this->pid_speed.pid_calc();
}
