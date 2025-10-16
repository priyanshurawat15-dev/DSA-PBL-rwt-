#include <stdlib.h>
#include <string.h>
#include "timetable.h"
#include "structures.h"

// --- internal helpers ---

static bool occupy_range(HashTable* ht, const char* room, Day d,
                         int start_min, int dur, Session s) {
    // clash check
    for (int m = 0; m < dur; ++m) {
        char key[64]; make_slot_key(room, d, start_min + m, key);
        Session tmp;
        if (ht_get(ht, key, &tmp)) return false;
    }
    // place
    for (int m = 0; m < dur; ++m) {
        char key[64]; make_slot_key(room, d, start_min + m, key);
        ht_put(ht, key, s);
    }
    return true;
}

static void free_range(HashTable* ht, const char* room, Day d,
                       int start_min, int dur) {
    for (int m = 0; m < dur; ++m) {
        char key[64]; make_slot_key(room, d, start_min + m, key);
        ht_remove(ht, key);
    }
}

// --- public ---

Timetable* tt_create(void) {
    Timetable* tt = (Timetable*)malloc(sizeof(Timetable));
    if (!tt) return NULL;
    tt->slots = ht_create(4096);
    sq_init(&tt->pending);
    return tt;
}

void tt_free(Timetable* tt) {
    if (!tt) return;
    ht_free(tt->slots);
    sq_clear(&tt->pending);
    free(tt);
}

bool tt_is_free(Timetable* tt, const char* room, Day d, Time start, int dur) {
    int s = time_to_minutes(start);
    for (int m = 0; m < dur; ++m) {
        char key[64]; make_slot_key(room, d, s + m, key);
        Session tmp;
        if (ht_get(tt->slots, key, &tmp)) return false;
    }
    return true;
}

bool tt_add_session(Timetable* tt, Session s) {
    int start_min = time_to_minutes(s.start);
    if (occupy_range(tt->slots, s.room_id, s.day, start_min, s.duration_min, s))
        return true;
    // clash → queue
    sq_push(&tt->pending, s);
    return false;
}

bool tt_remove_session(Timetable* tt, const char* room, Day d, Time start) {
    // find the session at exact start to know duration
    int smin = time_to_minutes(start);
    char key0[64]; make_slot_key(room, d, smin, key0);
    Session found;
    if (!ht_get(tt->slots, key0, &found)) return false;
    free_range(tt->slots, room, d, smin, found.duration_min);
    return true;
}

int tt_find_free(Timetable* tt, const char* room, Day d,
                 int win_start, int win_end, int dur) {
    // step of 5 minutes for speed; change to 1 for exact scan
    for (int t = win_start; t + dur <= win_end; t += 5) {
        bool ok = true;
        for (int m = 0; m < dur; ++m) {
            char key[64]; make_slot_key(room, d, t + m, key);
            Session tmp;
            if (ht_get(tt->slots, key, &tmp)) { ok = false; break; }
        }
        if (ok) return t;
    }
    return -1;
}
