#ifndef QUEUE_H
#define QUEUE_H
#include "r_cg_userdefine.h"
#define UART_MESSAGE_SEND_BUFFER_SIZE 64
typedef struct queue_data
{
  uint8_t uart_send_buffer[UART_MESSAGE_SEND_BUFFER_SIZE - 3];
} data_t;
void queue_init(void);
bool enqueue_data(data_t *data, int len);
bool dequeue_data(data_t *data);
bool is_queue_empty(void);

#endif