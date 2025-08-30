#include "bsp_usb.h"
#include "usbd_cdc_if.h" // 必须包含此文件以使用USB发送函数
#include <stdio.h>       // 用于 sprintf
#include <string.h>      // 用于 strlen

/**
  * @brief          通过USB虚拟串口向上位机发送波形数据
  * @param[in]      data1: 要发送的第一条曲线的数据 (例如：目标角度)
  * @param[in]      data2: 要发送的第二条曲线的数据 (例如：实际角度)
  * @retval         无
  */
void send_waveform_to_pc(float data1, float data2)
{
    // 定义一个足够大的缓冲区来存放要发送的字符串
    char tx_buffer[100];

    // 使用sprintf将两个浮点数格式化成 "数值1,数值2\n" 的字符串格式
    // %.2f 表示保留两位小数的浮点数
    sprintf(tx_buffer, "%.2f,%.2f\n", data1, data2);

    // 调用底层的USB发送函数
    CDC_Transmit_HS((uint8_t*)tx_buffer, strlen(tx_buffer));
	
}
