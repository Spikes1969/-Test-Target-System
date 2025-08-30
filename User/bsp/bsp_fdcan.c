// bsp_fdcan.c
#include "bsp_fdcan.h"
#include "fdcan.h" // CubeMX生成的头文件，包含了hfdcan1, hfdcan2的定义

// 静态全局变量，用于存储从CAN总线接收并解析好的GM6020电机数据
// 我们只处理一个GM6020，ID假设为1
static motor_measure_t gm6020_motor_feedback;

//接着处理一个M3508电机，ID同样假设为1
static motor_measure_t m3508_motor_feedback;
/**
  * @brief          FDCAN总线初始化
  */
void bsp_can_init(void)
{
    FDCAN_FilterTypeDef fdcan_filter;
	
    // FDCAN过滤器通用配置 (接收所有标准ID)
	fdcan_filter.IdType = FDCAN_STANDARD_ID;
	fdcan_filter.FilterIndex = 0;
	fdcan_filter.FilterType = FDCAN_FILTER_MASK; // 掩码模式
	fdcan_filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
	fdcan_filter.FilterID1 = 0x000; // ID, 不关心
	fdcan_filter.FilterID2 = 0x000; // Mask, 0代表所有位都不关心，即接收所有ID

    // --- 配置FDCAN1 (用于M3508) ---
    HAL_FDCAN_ConfigFilter(&hfdcan1, &fdcan_filter);
    HAL_FDCAN_ConfigGlobalFilter(&hfdcan1, FDCAN_ACCEPT_IN_RX_FIFO0, FDCAN_REJECT, FDCAN_FILTER_REMOTE, FDCAN_FILTER_REMOTE);
    HAL_FDCAN_Start(&hfdcan1);
    HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);

    // --- 配置FDCAN2 (用于GM6020) ---
    // 可以为FDCAN2设置更精确的过滤器，只接收GM6020的ID
     fdcan_filter.FilterID1 = GM6020_CONTROL_GROUP_ID; // 目标ID yyh
     fdcan_filter.FilterID2 = 0x7FF; // 掩码，要求ID完全匹配
    HAL_FDCAN_ConfigFilter(&hfdcan2, &fdcan_filter); // 这里为了简单，也用通用过滤器
    HAL_FDCAN_ConfigGlobalFilter(&hfdcan2, FDCAN_ACCEPT_IN_RX_FIFO0, FDCAN_REJECT, FDCAN_FILTER_REMOTE, FDCAN_FILTER_REMOTE);
    HAL_FDCAN_Start(&hfdcan2);
    HAL_FDCAN_ActivateNotification(&hfdcan2, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);
}

/**
  * @brief          发送控制指令给GM6020电机 (ID 1-4)
  */
void can_send_gm6020_voltage(int16_t voltage_1, int16_t voltage_2, int16_t voltage_3, int16_t voltage_4)
{
    FDCAN_TxHeaderTypeDef tx_header;
    uint8_t tx_data[8];

    tx_header.Identifier = 0x1FF;           // 根据GM6020手册，控制ID 1-4的报文ID为0x1FF
    tx_header.IdType = FDCAN_STANDARD_ID;
    tx_header.TxFrameType = FDCAN_DATA_FRAME;
    tx_header.DataLength = FDCAN_DLC_BYTES_8; // 数据长度为8字节
    // 以下为经典CAN模式的固定配置
    tx_header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
    tx_header.BitRateSwitch = FDCAN_BRS_OFF;
    tx_header.FDFormat = FDCAN_CLASSIC_CAN;
    tx_header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
    tx_header.MessageMarker = 0;

    // 填充数据场
    tx_data[0] = (voltage_1 >> 8);
    tx_data[1] = voltage_1;
    tx_data[2] = (voltage_2 >> 8);
    tx_data[3] = voltage_2;
    tx_data[4] = (voltage_3 >> 8);
    tx_data[5] = voltage_3;
    tx_data[6] = (voltage_4 >> 8);
    tx_data[7] = voltage_4;

    // 通过 FDCAN2 发送报文
    HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &tx_header, tx_data);
}

/**
  * @brief          获取GM6020电机反馈数据结构体的指针
  */
const motor_measure_t* get_gm6020_motor_measure_point(void)
{
    return &gm6020_motor_feedback;
}

/**
  * @brief          发送控制指令给M3508电机 (ID 1-4)
  */

 void can_send_m3508_current(int16_t current_1, int16_t current_2, int16_t current_3, int16_t current_4)
  {
      FDCAN_TxHeaderTypeDef tx_header;
      uint8_t tx_data[8];
  
      tx_header.Identifier = 0x200;           // 根据M3508手册，控制ID 1-4的报文ID为0x200
      tx_header.IdType = FDCAN_STANDARD_ID;
      tx_header.TxFrameType = FDCAN_DATA_FRAME;
      tx_header.DataLength = FDCAN_DLC_BYTES_8; // 数据长度为8字节
      // 以下为经典CAN模式的固定配置
      tx_header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
      tx_header.BitRateSwitch = FDCAN_BRS_OFF;
      tx_header.FDFormat = FDCAN_CLASSIC_CAN;
      tx_header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
      tx_header.MessageMarker = 0;  
  
      // 填充数据场
      tx_data[0] = (current_1 >> 8);
      tx_data[1] = current_1;
      tx_data[2] = (current_2 >> 8);
      tx_data[3] = current_2;
      tx_data[4] = (current_3 >> 8);
      tx_data[5] = current_3;
      tx_data[6] = (current_4 >> 8);
      tx_data[7] = current_4;
  
      // 通过 FDCAN1 发送报文
      HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &tx_header, tx_data);
 } 
 
 /**
  * @brief          获取M3508电机反馈数据结构体的指针
  */
const motor_measure_t* get_m3508_motor_measure_point(void)
{
    return &m3508_motor_feedback;
}

  /**
  * @brief          FDCAN接收中断回调函数
  * @param          hfdcan: FDCAN句柄指针
  * @param          RxFifo0ITs: 中断标志
  * @retval         无
  * @description    这是所有FDCAN外设共用的回调函数，需要在此处区分是哪个CAN口收到了数据
  */

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{
    FDCAN_RxHeaderTypeDef rx_header;
    uint8_t rx_data[8];

    if (hfdcan->Instance == FDCAN1) // 来自CAN1的消息 (M3508)
    {
        HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &rx_header, rx_data);
        // 判断是不是M3508电机(ID=1)的反馈报文 (反馈ID = 0x200 + ID)
        if(rx_header.Identifier == 0x201)
        {
            // 解析数据并存入我们的全局结构体
            m3508_motor_feedback.ecd = (uint16_t)(rx_data[0] << 8 | rx_data[1]);
            m3508_motor_feedback.speed_rpm = (int16_t)(rx_data[2] << 8 | rx_data[3]);
            m3508_motor_feedback.given_current = (int16_t)(rx_data[4] << 8 | rx_data[5]);
            m3508_motor_feedback.temperate = rx_data[6];
            m3508_motor_feedback.last_ecd = m3508_motor_feedback.ecd;
        }
        // 在这里可以继续添加对其他ID的M3508电机的解析...
    }
    else if (hfdcan->Instance == FDCAN2) // 来自CAN2的消息 (GM6020)
    {
        HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &rx_header, rx_data);

        // 判断是不是GM6020电机(ID)的反馈报文 (这里用了宏定义) yyh
        if (rx_header.Identifier == GM6020_CONTROL_GROUP_ID)
        {
            // 解析数据并存入我们的全局结构体
            gm6020_motor_feedback.ecd = (uint16_t)(rx_data[0] << 8 | rx_data[1]);
            gm6020_motor_feedback.speed_rpm = (int16_t)(rx_data[2] << 8 | rx_data[3]);
            gm6020_motor_feedback.given_current = (int16_t)(rx_data[4] << 8 | rx_data[5]);
            gm6020_motor_feedback.temperate = rx_data[6];
            gm6020_motor_feedback.last_ecd = gm6020_motor_feedback.ecd;
        }
        // 在这里可以继续添加对其他ID的GM6020电机的解析...
    }
}

