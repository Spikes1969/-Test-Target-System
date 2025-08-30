#include "pid.h"

#include "user_lib.h" 

#define LimitMax(input, max)            \
    {                                   \
        if (input > max)                \
        {                               \
            input = max;                \
        }                               \
        else if (input < -max)          \
        {                               \
            input = -max;               \
        }                               \
    }

/**
 * @brief          PID结构数据初始化
 * @param[in]      mode_: PID_SPEED 或 PID_ANGLE
 * @param[in]      pid_parm: 包含6个参数的数组 {Kp, Ki, Kd, Kf, max_iout, max_out}
 * @param[in]      ref_: 指向反馈值的指针
 * @param[in]      set_: 指向目标值的指针
 */
void Pid::init(pid_mode_e mode_, const fp32 *pid_parm, fp32 *ref_, fp32 *set_, fp32 erro_delta_)
{
    mode = mode_;
    data.Kp = pid_parm[0];
    data.Ki = pid_parm[1];
    data.Kd = pid_parm[2];
    data.kf = pid_parm[3];
    data.max_iout = pid_parm[4];
    data.max_out = pid_parm[5];

    data.set = set_;
    data.ref = ref_;
    data.error = *set_ - *ref_;
    data.set_last = *set_;
    if (data.mode == PID_ANGLE)
        data.error_delta = erro_delta_;
}

/**
 * @brief          PID核心计算函数
 * @retval         PID最终输出
 * @note           这是一个简化的PIDF实现。
 * Ki和Kd参数的值需要与调用周期进行耦合计算。
 */
fp32 Pid::pid_calc()
{
    // 更新误差
    data.last_error = data.error;
    data.error = *data.set - *data.ref;

    // 根据模式处理误差
    if (mode == PID_SPEED)
    {
        data.error_delta = data.error - data.last_error;
    }
    else if (mode == PID_ANGLE)
    {// 1. 计算原始误差
        data.error = *data.set - *data.ref;

        // 2. 处理编码器值的“卷绕”问题
        // 如果误差的绝对值大于半圈(4096)，说明走另一边更近
        if (data.error > 4096)
        {
            data.error -= 8192; // 例如：目标100，当前8000，误差-7900，应该走+292
        }
        else if (data.error < -4096)
        {
            data.error += 8192; // 例如：目标8000，当前100，误差7900，应该走-292
        }

        data.error_delta = data.error - data.last_error;
    }

    // 计算PIDF各项输出
    data.Pout = data.Kp * data.error;
    data.Iout += data.Ki * data.error;
    data.Dout = data.Kd * (data.error_delta);
    data.Fout = data.kf * (*data.set - data.set_last);

    data.set_last = *data.set;

    // 积分限幅
    LimitMax(data.Iout, data.max_iout);

    // 计算总输出
    data.out = data.Pout + data.Iout + data.Dout + data.Fout;
    
    // 总输出限幅
    LimitMax(data.out, data.max_out);

    return data.out;
}

/**
 * @brief          清除PID所有状态和输出
 */
void Pid::pid_clear()
{
    data.last_error = 0;
    data.error = 0;
    // 注意：这里会修改外部变量的值
     if(data.set != nullptr) *data.set = 0;
    if(data.ref != nullptr) *data.ref = 0;
    
    data.out = 0;
    data.Pout = 0;
    data.Iout = 0;
    data.Dout = 0;
    data.Fout = 0;
}

/**
 * @brief          软清除，只清除积分项和历史误差
 */
void Pid::Clear()
{
    data.last_error = 0;
    data.Iout = 0;
    data.Dout = 0;
    data.out = 0;
}
