#ifndef BSP_USB_H
#define BSP_USB_H

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief          通过USB虚拟串口向上位机发送波形数据
  * @param[in]      data1: 要发送的第一条曲线的数据
  * @param[in]      data2: 要发送的第二条曲线的数据
  * @retval         无
  * @description    函数内部会将两个浮点数格式化成"data1,data2\n"的字符串并发送
  */
void send_waveform_to_pc(float data1, float data2);


#ifdef __cplusplus
}
#endif // 结束 extern "C"

#endif // BSP_USB_H

