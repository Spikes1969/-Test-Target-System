#ifndef MOTOR_H
#define MOTOR_H

#include "pid.h"
#include "target_state.h"

// PID参数定义
#define M3508_SPEED_PID_KP       15.0f
#define M3508_SPEED_PID_KI       0.05f
#define M3508_SPEED_PID_KD       0.0f
#define M3508_SPEED_PID_MAX_IOUT 3000.0f
#define M3508_SPEED_PID_MAX_OUT  15000.0f

#define GM6020_SPEED_PID_KP       70.0f
#define GM6020_SPEED_PID_KI       2.0f
#define GM6020_SPEED_PID_KD       10.0f
#define GM6020_SPEED_PID_MAX_IOUT 5000.0f
#define GM6020_SPEED_PID_MAX_OUT  25000.0f

/**
 * @class M3508_Motor
 * @brief 底层的M3508电机驱动类
 */
class M3508_Motor {
public:
    const motor_measure_t *motor_measure;
    Pid pid_speed;
    fp32 speed_set, speed, current_set;
    void init(void);
    void speed_control(void);
private:
    void init_pid_param(void);
};

/**
 * @class GM6020_Motor
 * @brief 底层的GM6020电机驱动类
 */
class GM6020_Motor {
public:
    const motor_measure_t *motor_measure;
    Pid pid_speed;
    fp32 speed_set, speed, voltage_set;
    void init(void);
    void speed_control(void);
private:
    void init_pid_param(void);
};

/**
 * @class TargetController
 * @brief 移动标靶业务逻辑控制器
 */
class TargetController {
public:
    void init(void);
    void run(void);
private:
    M3508_Motor m3508_motor;
    GM6020_Motor gm6020_motor;
    Target_State_t state;
    float time_s;

    void update_feedback(void);
    void update_state_machine(void);
    void execute_control(void);
};

#endif // MOTOR_H
