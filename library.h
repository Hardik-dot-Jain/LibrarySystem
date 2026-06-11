#ifndef LIBRARY_H
#define LIBRARY_H

#include "book.h"
#include "avl.h"
#include "heap.h"
#include "student.h"

typedef struct {
    AVLNode  *books;        /* AVL tree indexed by title */
    WaitHeap  waitlist;     /* priority waitlist         */
    FineHeap  fines;        /* max-heap of fines         */
    HashMap   students;     /* hash map of students      */
    int       day;          /* simulated day counter     */
} Library;

/* setup */
void library_init(Library *lib);
void library_free(Library *lib);

/* book operations */
void library_add_book   (Library *lib, const char *isbn, const char *title,
                         const char *author, const char *genre, int copies);
void library_remove_book(Library *lib, const char *title);
void library_search_book(Library *lib, const char *title);
void library_list_books (Library *lib);

/* student operations */
void library_add_student (Library *lib, const char *id, const char *name,
                          int year);
void library_view_student(Library *lib, const char *id);
void library_list_students(Library *lib);

/* borrow / return */
void library_issue_book (Library *lib, const char *student_id, const char *title);
void library_return_book(Library *lib, const char *student_id, const char *isbn);

/* waitlist */
void library_show_waitlist   (Library *lib);
void library_process_waitlist(Library *lib);

/* fines */
void library_pay_fine (Library *lib, const char *student_id, float amount);
void library_show_fines(Library *lib);

/* time */
void library_advance_day(Library *lib, int days);

#endif
