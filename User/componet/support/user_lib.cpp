#include "user_lib.h"
#include <math.h> // 引入标准数学库以使用 fmodf 函数

/**
  * @brief          将一个角度约束在-PI到+PI之间
  * @param[in]      angle: 输入的角度 (弧度制)
  * @retval         被约束后的角度
  */
fp32 rad_format(fp32 angle)
{
    // 使用fmodf函数计算angle除以2*PI的浮点余数
    // fmodf(x, y) 的结果与x符号相同, 范围是 (-y, y)
    // 所以temp的范围是 (-2*PI, 2*PI)
    fp32 temp = fmodf(angle, 2.0f * PI);

    // 将结果约束在[-PI, PI]范围内
    if (temp > PI)
    {
        // 例如：输入190度(约3.31 rad)，temp约为-3.0 rad(-170度)，错误
        // temp=fmodf(3.31, 6.28)=3.31, 3.31>3.14, temp=3.31-6.28=-2.97
        temp -= 2.0f * PI;
    }
    else if (temp < -PI)
    {
        // 例如：输入-190度(约-3.31 rad)，temp约为-3.31, -3.31<-3.14, temp=-3.31+6.28=2.97(170度)
        temp += 2.0f * PI;
    }
    
    return temp;
}

// 未来可以把其他通用的数学工具函数实现在这里
// 例如：
// fp32 abs_limit(fp32 input, fp32 max)
// {
//     ...
// }
