#ifndef USER_LIB_H
#define USER_LIB_H

#include "struct_typedef.h" // 引入我们自己的类型定义，以使用 fp32

// extern "C" 结构，确保C++文件(如pid.cpp)能正确链接到C文件(user_lib.c)中的函数
#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief          将一个角度约束在-PI到+PI之间 (弧度制)
  * @param[in]      angle: 输入的角度
  * @retval         被约束在[-PI, PI]范围内的角度
  * @description    用于处理角度从360度到0度的“卷绕”问题，确保PID误差计算的连续性
  */
fp32 rad_format(fp32 angle);

// 未来可以把其他通用的数学工具函数声明在这里
// 例如：
// fp32 abs_limit(fp32 input, fp32 max);
// ...

#ifdef __cplusplus
}
#endif

#endif // USER_LIB_H
