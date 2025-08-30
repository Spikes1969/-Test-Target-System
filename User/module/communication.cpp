#include "communication.h"
#include "drv_uart.h"
#include "target_state.h"
#include <string.h>

// 注意：此文件中不再定义全局对象 g_communication
// 它由 start_task.cpp 统一管理

// 外部引用全局状态变量
extern Target_State_t g_target_state;
// 静态队列句柄，用于中断回调
static QueueHandle_t static_rx_queue_handle;

void Communication::init(void) {
    rx_queue_handle = xQueueCreate(5, sizeof(Comm_Rx_Packet_t));
    if (rx_queue_handle == NULL) while(1);
    static_rx_queue_handle = rx_queue_handle;
    UART_Init(&huart2, Communication::uart_rx_callback, 50);
}

void Communication::run(void) {
    Comm_Rx_Packet_t rx_packet;
    if (xQueueReceive(rx_queue_handle, &rx_packet, portMAX_DELAY) == pdTRUE) {
        for (uint16_t i = 0; i < rx_packet.length; i++) {
            parse_command(rx_packet.buffer[i]);
        }
    }
}

void Communication::parse_command(uint8_t command) {
#if (TARGET_DEBUG_MODE == 0)
    switch (command) {
        case '0': g_target_state.rotation_mode = ROTATION_MODE_STOP; break;
        case '1': g_target_state.rotation_mode = ROTATION_MODE_CONST_LOW; break;
        case '2': g_target_state.rotation_mode = ROTATION_MODE_CONST_HIGH; break;
        case '3': g_target_state.rotation_mode = ROTATION_MODE_SIN_WAVE; break;
        case 's': g_target_state.linear_state.is_moving = true; break;
        case 'p': g_target_state.linear_state.is_moving = false; break;
        default: break;
    }
#endif
}

void Communication::uart_rx_callback(uint8_t *data, uint16_t size) {
    Comm_Rx_Packet_t rx_packet;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (size > 0 && size < COMM_BUFFER_SIZE) {
        memcpy(rx_packet.buffer, data, size);
        rx_packet.length = size;
        xQueueSendFromISR(static_rx_queue_handle, &rx_packet, &xHigherPriorityTaskWoken);
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
// created by YYH on 2025


