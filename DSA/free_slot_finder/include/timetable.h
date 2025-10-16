#ifndef TIMETABLE_H
#define TIMETABLE_H

#include <stdbool.h>
#include "hash_table.h"
#include "session_queue.h"

typedef struct {
    HashTable*   slots;        // occupied minutes: key -> Session
    SessionQueue pending;        // waiting list when clash hota hai
} Timetable;

Timetable* tt_create(void);
void  tt_free(Timetable* tt);

                  // Add session: agar poori range free hai to place karega; warna queue me daal dega.

bool tt_add_session(Timetable* tt, Session s);       // Return: true = placed, false = queued


// Exact match remove by (room, day, start time)
bool tt_remove_session(Timetable* tt, const char* room, Day d, Time start);


// Check free window [start, start+dur)
bool tt_is_free(Timetable* tt, const char* room, Day d, Time start, int dur);


// Given window [win_start, win_end), find first start minute that fits 'dur'.
// Returns starting minute from 00:00 (e.g., 540 for 09:00) or -1 if none.
int  tt_find_free(Timetable* tt, const char* room, Day d,
 int window_start_min, int window_end_min, int duration_min);

#endif
