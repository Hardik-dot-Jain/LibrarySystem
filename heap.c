#include <stdio.h>
#include <string.h>
#include "book.h"
#include "heap.h"

/* ======================= WAIT HEAP (Min) ======================= */

void wait_init(WaitHeap *h) { h->size = 0; }

static void wswap(WaitEntry *a, WaitEntry *b) { WaitEntry t = *a; *a = *b; *b = t; }

static int wless(WaitEntry *a, WaitEntry *b) {
    if (a->priority != b->priority) return a->priority < b->priority;
    return a->cgpa_rank < b->cgpa_rank;
}

void wait_push(WaitHeap *h, WaitEntry e) {
    if (h->size >= HEAP_MAX) { printf("  [!] Waitlist full\n"); return; }
    h->data[h->size++] = e;
    int i = h->size - 1;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (wless(&h->data[i], &h->data[p])) { wswap(&h->data[i], &h->data[p]); i = p; }
        else break;
    }
}

WaitEntry wait_pop(WaitHeap *h) {
    WaitEntry top = h->data[0];
    h->data[0] = h->data[--h->size];
    int i = 0;
    while (1) {
        int s = i, l = 2*i+1, r = 2*i+2;
        if (l < h->size && wless(&h->data[l], &h->data[s])) s = l;
        if (r < h->size && wless(&h->data[r], &h->data[s])) s = r;
        if (s == i) break;
        wswap(&h->data[i], &h->data[s]); i = s;
    }
    return top;
}

int wait_empty(WaitHeap *h) { return h->size == 0; }

void wait_print(WaitHeap *h) {
    if (h->size == 0) { printf("  (waitlist is empty)\n"); return; }
    printf("  %-20s %-20s %-10s %-10s\n", "Student ID", "Book ISBN", "Priority", "CGPA Rank");
    printf("  %-20s %-20s %-10s %-10s\n", "----------", "---------", "--------", "---------");
    for (int i = 0; i < h->size; i++)
        printf("  %-20s %-20s %-10d %-10d\n",
               h->data[i].student_id, h->data[i].book_isbn,
               h->data[i].priority,   h->data[i].cgpa_rank);
}

/* ======================= FINE HEAP (Max) ======================= */

void fine_init(FineHeap *h) { h->size = 0; }

static void fswap(FineEntry *a, FineEntry *b) { FineEntry t = *a; *a = *b; *b = t; }
static int  fmore(FineEntry *a, FineEntry *b) { return a->fine > b->fine; }

void fine_push(FineHeap *h, FineEntry e) {
    if (h->size >= HEAP_MAX) return;
    h->data[h->size++] = e;
    int i = h->size - 1;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (fmore(&h->data[i], &h->data[p])) { fswap(&h->data[i], &h->data[p]); i = p; }
        else break;
    }
}

FineEntry fine_pop(FineHeap *h) {
    FineEntry top = h->data[0];
    h->data[0] = h->data[--h->size];
    int i = 0;
    while (1) {
        int b = i, l = 2*i+1, r = 2*i+2;
        if (l < h->size && fmore(&h->data[l], &h->data[b])) b = l;
        if (r < h->size && fmore(&h->data[r], &h->data[b])) b = r;
        if (b == i) break;
        fswap(&h->data[i], &h->data[b]); i = b;
    }
    return top;
}

void fine_update(FineHeap *h, const char *id, float new_fine) {
    for (int i = 0; i < h->size; i++) {
        if (strcmp(h->data[i].student_id, id) == 0) {
            h->data[i].fine = new_fine;
            /* rebuild heap from scratch (simple; s <= 200) */
            FineHeap tmp; fine_init(&tmp);
            for (int j = 0; j < h->size; j++) fine_push(&tmp, h->data[j]);
            *h = tmp;
            return;
        }
    }
}

void fine_print(FineHeap *h) {
    if (h->size == 0) { printf("  (no outstanding fines)\n"); return; }
    FineHeap tmp = *h;   /* print without destroying original */
    printf("  %-20s %-25s %-14s %s\n", "Student ID", "Name", "Days Overdue", "Fine (Rs)");
    printf("  %-20s %-25s %-14s %s\n", "----------", "----", "------------", "---------");
    while (tmp.size > 0) {
        FineEntry e = fine_pop(&tmp);
        printf("  %-20s %-25s %-14d Rs %.2f\n",
               e.student_id, e.student_name, e.days_overdue, e.fine);
    }
}
