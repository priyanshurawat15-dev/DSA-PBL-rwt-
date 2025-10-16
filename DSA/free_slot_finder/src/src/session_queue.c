#ifndef SESSION_QUEUE_H
#define SESSION_QUEUE_H
#include <stdio.h>
#include <string.h>
#define max_queue 50
#define max_teachers 10


typedef struct{int id; char name[50]; char subject[50];} student;
typedef struct{int id; char name[50]; char subject[50]; int is_free;} teacher;
typedef struct{student queue[max_queue]; int front; int rear;} student_queue;


void init_queue(student_queue *q){q->front=-1;q->rear=-1;}
int is_empty(student_queue *q){return q->front==-1;}
int is_full(student_queue *q){return q->rear==max_queue-1;}
void enqueue(student_queue *q, student s){
    if(is_full(q)){printf("oops! queue full \n");
    return;}
    if(q->front==-1)
    q->front=0;q->rear++;q->queue[q->rear]=s;
    
    printf("%s added to queue for %s\n",s.name,s.subject);}

student dequeue(student_queue *q){
    student s={0,"",""};if(is_empty(q))
    {printf("no students in queue \n");
        return s;}
        s=q->queue[q->front];
        if(q->front==q->rear)
        q->front=q->rear=-1;
        else
         q->front++;return s;}
void serve_next_student(teacher *t, student_queue *q){
    if(!t->is_free){
        printf("%s is busy \n",t->name);
        return;}
        if(is_empty(q)){
            printf("no students waiting for %s \n",t->name);return;}
        student s=dequeue(q);printf("hey %s! being helped by %s 🎓\n",s.name,t->name);
        t->is_free=0;}
void mark_teacher_free(teacher *t){
    t->is_free=1;printf("%s now free \n",t->name);}
#endif
