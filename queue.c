#include "queue.h"
#include "r_cg_userdefine.h"
#define MAX_QUEUE_SIZE 5 // If you want to put the size in the header
struct Queue
{
  data_t data[MAX_QUEUE_SIZE]; // Array to hold the queue elements
  int front;
  int rear;
  int size;
};
struct Queue q;
// Function to initialize the queue
void initQueue(struct Queue *q)
{
  q->front = 0;
  q->rear = -1;
  q->size = 0;
}

// Function to add an element to the queue (enqueue)
bool enqueue(struct Queue *q, data_t *data)
{
  if (q->size == MAX_QUEUE_SIZE)
  {
    return false;
  }
  q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
  memcpy(&q->data[q->rear], data, sizeof(data_t));
  q->size++;
  return true;
}

// Function to remove an element from the queue (dequeue)
bool dequeue(struct Queue *q, data_t *data)
{
  if (q->size == 0)
  {
    return false;
  }
  memcpy(data, &q->data[q->front], sizeof(data_t));
  q->front = (q->front + 1) % MAX_QUEUE_SIZE;
  q->size--;
  return true;
}

// Function to check if the queue is empty
bool queue_is_empty(struct Queue *q)
{
  return q->size == 0;
}

// Function to get the front element of the queue
bool front(struct Queue *q, data_t *data)
{
  if (queue_is_empty(q))
  {
    return false;
  }
  memcpy(data, &q->data[q->front], sizeof(data_t));
  return true;
}

// Function to get the size of the queue
int size(struct Queue *q)
{
  return q->size;
}

void queue_init(void)
{
  initQueue(&q);
}

bool enqueue_data(data_t *data, int len)
{
  data->uart_send_buffer[len] = '\0';
  return enqueue(&q, data);
}

bool dequeue_data(data_t *data)
{
  return dequeue(&q, data);
}

bool is_queue_empty(void)
{
  return queue_is_empty(&q);
}