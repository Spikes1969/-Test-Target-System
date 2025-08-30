#include "bsp_can.h"
#include "can.h"
#include "struct_typedef.h"
#include "main.h" 

// 定义一个静态全局变量，用于存储从CAN总线接收并解析好的GM6020电机数据
// static关键字使其只在本文件内可见，保证了数据的封装性
static motor_measure_t gm6020_motor_feedback;

/**
  * @brief          CAN总线初始化
  * @param          无
  * @retval         无
  */
void bsp_can_init(void)
{
    CAN_FilterTypeDef can_filter_st;
    can_filter_st.FilterActivation = ENABLE;
    can_filter_st.FilterMode = CAN_FILTERMODE_IDMASK;
    can_filter_st.FilterScale = CAN_FILTERSCALE_32BIT;
    can_filter_st.FilterIdHigh = 0x0000;
    can_filter_st.FilterIdLow = 0x0000;
    can_filter_st.FilterMaskIdHigh = 0x0000;
    can_filter_st.FilterMaskIdLow = 0x0000;
    can_filter_st.FilterBank = 0; // 使用0号滤波器
    can_filter_st.FilterFIFOAssignment = CAN_RX_FIFO0; // 关联到FIFO0
    
    // 配置滤波器
    HAL_CAN_ConfigFilter(&hcan1, &can_filter_st);
    // 启动CAN1
    HAL_CAN_Start(&hcan1);
    // 开启接收中断
    HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);
}

/**
  * @brief          发送控制指令给GM6020电机 (ID 1-4)
  */
void can_send_gm6020_voltage(int16_t voltage_1, int16_t voltage_2, int16_t voltage_3, int16_t voltage_4)
{
    CAN_TxHeaderTypeDef tx_header;
    uint8_t             tx_data[8];

    tx_header.StdId = 0x1FF; // 根据GM6020手册，控制ID 1-4的报文ID为0x1FF
    tx_header.IDE   = CAN_ID_STD;
    tx_header.RTR   = CAN_RTR_DATA;
    tx_header.DLC   = 8;

    // 填充数据场
    tx_data[0] = (voltage_1 >> 8);   // 高8位
    tx_data[1] = voltage_1;         // 低8位
    tx_data[2] = (voltage_2 >> 8);
    tx_data[3] = voltage_2;
    tx_data[4] = (voltage_3 >> 8);
    tx_data[5] = voltage_3;
    tx_data[6] = (voltage_4 >> 8);
    tx_data[7] = voltage_4;

    // 发送报文
    uint32_t mailbox; // 定义一个真实变量
	HAL_CAN_AddTxMessage(&hcan1, &tx_header, tx_data, &mailbox); // 将变量地址传入
}

/**
  * @brief          获取GM6020电机反馈数据结构体的指针
  */
const motor_measure_t* get_gm6020_motor_measure_point(void)
{
    return &gm6020_motor_feedback;
}

/**
  * @brief          CAN接收中断回调函数 (在FIFO0)
  * @param          hcan: CAN句柄指针
  * @retval         无
  * @description    当FIFO0接收到新消息时，此函数会被HAL库自动调用
  */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef rx_header;
    uint8_t             rx_data[8];

    // 从FIFO0中获取消息
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);

    // 判断是不是GM6020电机(ID=1)的反馈报文 (反馈ID = 0x204 + ID)
    if (rx_header.StdId == 0x205) 
    {
        // 是的，解析数据并存入我们的全局结构体
        gm6020_motor_feedback.ecd = (uint16_t)(rx_data[0] << 8 | rx_data[1]);
        gm6020_motor_feedback.speed_rpm = (int16_t)(rx_data[2] << 8 | rx_data[3]);
        gm6020_motor_feedback.given_current = (int16_t)(rx_data[4] << 8 | rx_data[5]); // 这是实际转矩电流
        gm6020_motor_feedback.temperate = rx_data[6];
        gm6020_motor_feedback.last_ecd = gm6020_motor_feedback.ecd; // 更新上次角度值
    }
}
