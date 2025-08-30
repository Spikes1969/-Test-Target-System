#ifndef PID_H
#define PID_H

#ifdef __cplusplus
#include "struct_typedef.h"

// 定义PID的工作模式：速度环或角度环
typedef enum
{
    PID_SPEED = 0,
    PID_ANGLE,
} pid_mode_e;

// PID核心数据结构体，包含了所有参数和中间变量
typedef struct
{
    uint8_t mode;
    // PIDF 四参数
    fp32 Kp;
    fp32 Ki;
    fp32 Kd;
    fp32 kf; // 前馈(Feedforward)系数
    // 输出限幅
    fp32 max_iout; // 最大积分输出 (用于积分抗饱和)
    fp32 max_out;  // 最大总输出

    // 指向外部变量的指针
    fp32 *set; // 指向目标值
    fp32 *ref; // 指向反馈值

    // 内部计算变量
    fp32 error;
    fp32 last_error;
    fp32 set_last;      // 上一次的目标值 (用于前馈计算)
    fp32 error_delta;   // 误差的微分项

    // 各项输出值
    fp32 out;
    fp32 Pout;
    fp32 Iout;
    fp32 Dout;
    fp32 Fout;
} pid_data_t;

// PID控制器类
class Pid {
public:
    uint8_t mode;
    pid_data_t data;

    // --- 公有成员函数 ---
    void init(pid_mode_e mode_, const fp32 *pid_parm, fp32 *ref_, fp32 *set_, fp32 erro_delta_);
    fp32 pid_calc();
    void pid_clear();
    void Clear();

    // (以下为被注释掉的严谨版本pid_calc所需的工具)
    // fp32 cycleTime[3];
    // fp32 getCycleT();
};

#endif
#endif // PID_H
