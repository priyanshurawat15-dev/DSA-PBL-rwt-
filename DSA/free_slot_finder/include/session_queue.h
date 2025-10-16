#ifndef SESSION_QUEUE_H
#define SESSION_QUEUE_H
#include <stdbool.h>
#include "structures.h"

typedef struct QNode {
    Session s;
    struct QNode* next;
} QNode;

typedef struct {
    QNode* front;
    QNode* back;
    int size;
} SessionQueue;

void sq_init(SessionQueue* q);
bool sq_empty(SessionQueue* q);
void sq_push(SessionQueue* q, Session s);
bool sq_pop(SessionQueue* q, Session* out);
void sq_clear(SessionQueue* q);

#endif
