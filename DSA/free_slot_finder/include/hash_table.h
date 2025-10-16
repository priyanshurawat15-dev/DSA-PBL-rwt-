#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>
#include "structures.h"

// Chaining-based simple hash table: key -> Session
// Key format: "ROOM|DAY|MINUTE" (e.g., "C305|0|600")

typedef struct HTNode {
    char key[64];
    Session value;
    struct HTNode* next;
} HTNode;

typedef struct {
    HTNode** buckets;
    int capacity;   // number of buckets
    int size;       // stored pairs
} HashTable;

// API
HashTable* ht_create(int capacity);  // e.g., 4096
void       ht_free(HashTable* ht);

bool       ht_put(HashTable* ht, const char* key, Session val);
bool       ht_get(HashTable* ht, const char* key, Session* out);
bool       ht_remove(HashTable* ht, const char* key);

unsigned   ht_hash(const char* s);   // djb2
void       make_slot_key(const char* room, Day d, int minute, char out[64]);

#endif
