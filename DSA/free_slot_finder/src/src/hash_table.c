#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "hash_table.h"

//  Internal helpers 
static HTNode* node_new(const char* k, Session v) {
    HTNode* n = (HTNode*)malloc(sizeof(HTNode));
    if (!n) return NULL;
    strcpy(n->key, k);
    n->value = v;
    n->next = NULL;
    return n;
}

// djb2 hash
unsigned ht_hash(const char* s) {
    unsigned long h = 5381;
    int c;
    while ((c = *s++)) h = ((h << 5) + h) + (unsigned)c;
    return (unsigned)h;
}

HashTable* ht_create(int cap) {
    HashTable* ht = (HashTable*)malloc(sizeof(HashTable));
    if (!ht) return NULL;
    ht->capacity = cap;
    ht->size = 0;
    ht->buckets = (HTNode**)calloc(cap, sizeof(HTNode*));
    return ht;
}

void ht_free(HashTable* ht) {
    if (!ht) return;
    for (int i = 0; i < ht->capacity; ++i) {
        HTNode* cur = ht->buckets[i];
        while (cur) { HTNode* nx = cur->next; free(cur); cur = nx; }
    }
    free(ht->buckets);
    free(ht);
}

bool ht_put(HashTable* ht, const char* key, Session val) {
    unsigned idx = ht_hash(key) % ht->capacity;
    HTNode* head = ht->buckets[idx];
    for (HTNode* n = head; n; n = n->next) {
        if (strcmp(n->key, key) == 0) { n->value = val; return true; }
    }
    HTNode* n = node_new(key, val);
    if (!n) return false;
    n->next = head;
    ht->buckets[idx] = n;
    ht->size++;
    return true;
}

bool ht_get(HashTable* ht, const char* key, Session* out) {
    unsigned idx = ht_hash(key) % ht->capacity;
    for (HTNode* n = ht->buckets[idx]; n; n = n->next) {
        if (strcmp(n->key, key) == 0) { if (out) *out = n->value; return true; }
    }
    return false;
}

bool ht_remove(HashTable* ht, const char* key) {
    unsigned idx = ht_hash(key) % ht->capacity;
    HTNode* cur = ht->buckets[idx];
    HTNode* prev = NULL;
    while (cur) {
        if (strcmp(cur->key, key) == 0) {
            if (prev) prev->next = cur->next; else ht->buckets[idx] = cur->next;
            free(cur);
            ht->size--;
            return true;
        }
        prev = cur; cur = cur->next;
    }
    return false;
}

void make_slot_key(const char* room, Day d, int minute, char out[64]) {
    sprintf(out, "%s|%d|%d", room, (int)d, minute);
}
