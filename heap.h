#ifndef HEAP_H
#define HEAP_H

#define HEAP_MAX 200

/* ---- Waitlist (Min-Heap: lower priority number = higher priority) ---- */
typedef struct {
    char student_id[20];
    char book_isbn[MAX_ISBN];
    int  priority;     /* 1=final year, 4=first year */
    int  cgpa_rank;    /* lower = better CGPA */
} WaitEntry;

typedef struct {
    WaitEntry data[HEAP_MAX];
    int size;
} WaitHeap;

void       wait_init(WaitHeap *h);
void       wait_push(WaitHeap *h, WaitEntry e);
WaitEntry  wait_pop(WaitHeap *h);
int        wait_empty(WaitHeap *h);
void       wait_print(WaitHeap *h);

/* ---- Fine tracker (Max-Heap: highest fine on top) ---- */
typedef struct {
    char  student_id[20];
    char  student_name[60];
    float fine;
    int   days_overdue;
} FineEntry;

typedef struct {
    FineEntry data[HEAP_MAX];
    int size;
} FineHeap;

void      fine_init(FineHeap *h);
void      fine_push(FineHeap *h, FineEntry e);
FineEntry fine_pop(FineHeap *h);
void      fine_update(FineHeap *h, const char *id, float new_fine);
void      fine_print(FineHeap *h);

#endif
