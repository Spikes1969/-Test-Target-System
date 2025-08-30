#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include "main.h"
#include "FreeRTOS.h"
#include "queue.h"

#define COMM_BUFFER_SIZE 256
typedef struct {
    uint8_t buffer[COMM_BUFFER_SIZE];
    uint16_t length;
} Comm_Rx_Packet_t;

class Communication {

public:
    void init(void);
    void run(void);

private:
    QueueHandle_t rx_queue_handle;
    void parse_command(uint8_t command);
    static void uart_rx_callback(uint8_t *data, uint16_t size);
    
};

#endif // COMMUNICATION_H


