#ifndef STUDENT_H
#define STUDENT_H

#define HM_SIZE      128
#define MAX_BORROW   6
#define FINE_RATE    2.0f   /* Rs per day overdue */

typedef struct BorrowRecord {
    char book_isbn[20];
    char book_title[100];
    char copy_id[20];
    int  issue_day;
    int  due_day;
    int  returned;
} BorrowRecord;

typedef struct Student {
    char         id[20];
    char         name[60];
    int          year;
    int          borrow_count;
    BorrowRecord active[MAX_BORROW];
    BorrowRecord history[MAX_BORROW * 4];
    int          hist_count;
    float        total_fine;
    struct Student *next;
} Student;

typedef struct {
    Student *buckets[HM_SIZE];
} HashMap;

void     hm_init(HashMap *hm);
void     hm_insert(HashMap *hm, Student *s);
Student* hm_find(HashMap *hm, const char *id);
void     hm_print_all(HashMap *hm);
void     hm_free(HashMap *hm);

#endif
