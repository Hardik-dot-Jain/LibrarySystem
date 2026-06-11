#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

/* djb2 hash */
static unsigned int hm_hash(const char *key) {
    unsigned long h = 5381;
    for (int i = 0; key[i]; i++)
        h = ((h << 5) + h) + (unsigned char)key[i];
    return (unsigned int)(h % HM_SIZE);
}

void hm_init(HashMap *hm) {
    for (int i = 0; i < HM_SIZE; i++) hm->buckets[i] = NULL;
}

void hm_insert(HashMap *hm, Student *s) {
    unsigned int idx = hm_hash(s->id);
    s->next = hm->buckets[idx];
    hm->buckets[idx] = s;
}

Student* hm_find(HashMap *hm, const char *id) {
    Student *cur = hm->buckets[hm_hash(id)];
    while (cur) {
        if (strcmp(cur->id, id) == 0) return cur;
        cur = cur->next;
    }
    return NULL;
}

void hm_print_all(HashMap *hm) {
    printf("  %-15s %-25s %-6s %-10s %-10s\n",
           "Student ID", "Name", "Year", "Borrowed", "Fine(Rs)");
    printf("  %-15s %-25s %-6s %-10s %-10s\n",
           "----------", "----", "----", "--------", "--------");
    for (int i = 0; i < HM_SIZE; i++) {
        Student *cur = hm->buckets[i];
        while (cur) {
            printf("  %-15s %-25s %-6d %-10d Rs %.2f\n",
                   cur->id, cur->name, cur->year,
                   cur->borrow_count, cur->total_fine);
            cur = cur->next;
        }
    }
}

void hm_free(HashMap *hm) {
    for (int i = 0; i < HM_SIZE; i++) {
        Student *cur = hm->buckets[i];
        while (cur) {
            Student *nxt = cur->next;
            free(cur);
            cur = nxt;
        }
        hm->buckets[i] = NULL;
    }
}
