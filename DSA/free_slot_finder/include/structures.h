#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdbool.h>

// Days of the week (Mon-Sun)
typedef enum {
    MON, TUE, WED, THU, FRI, SAT, SUN
} Day;

//  Time structure (24-hour format)
typedef struct {
    int hour;
    int min;
} Time;

//  Classroom information
typedef struct {
    char id[16];      // e.g., "C305"
    int capacity;     // optional (can ignore if not needed)
} Classroom;

// Session information
typedef struct {
    char course[32];
    char teacher[32];
    char room_id[16];
    Day day;
    Time start;
    int duration_min;   // in minutes (e.g., 60, 90)
} Session;

// Utility function: convert time to total minutes
static inline int time_to_minutes(Time t) {
    return t.hour * 60 + t.min;
}

#endif
