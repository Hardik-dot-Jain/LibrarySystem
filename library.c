#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

#define BORROW_DAYS 14

/* ─────────────────── Setup ─────────────────── */

void library_init(Library *lib) {
    lib->books = NULL;
    wait_init(&lib->waitlist);
    fine_init(&lib->fines);
    hm_init(&lib->students);
    lib->day = 1;
}

void library_free(Library *lib) {
    avl_free(lib->books);
    hm_free(&lib->students);
}

/* ─────────────────── Books ─────────────────── */

void library_add_book(Library *lib, const char *isbn, const char *title,
                      const char *author, const char *genre, int copies) {
    Book *b = book_create(isbn, title, author, genre, copies);
    lib->books = avl_insert(lib->books, b);
    printf("  [+] Added: \"%s\"  (%d copies)\n", title, copies);
}

void library_remove_book(Library *lib, const char *title) {
    Book *b = avl_search(lib->books, title);
    if (!b) { printf("  [!] Book not found: %s\n", title); return; }
    lib->books = avl_delete(lib->books, title);
    book_free(b);
    printf("  [-] Removed: \"%s\"\n", title);
}

void library_search_book(Library *lib, const char *title) {
    Book *b = avl_search(lib->books, title);
    if (!b) { printf("  [!] Not found: \"%s\"\n", title); return; }
    printf("  [Found]\n");
    book_print(b);
}

void library_list_books(Library *lib) {
    printf("  %-20s %-40s %-25s  Avail\n", "ISBN", "Title", "Author");
    printf("  %-20s %-40s %-25s  -----\n", "----", "-----", "------");
    avl_inorder(lib->books);
}

/* ─────────────────── Students ─────────────────── */

void library_add_student(Library *lib, const char *id, const char *name,
                         int year) {
    if (hm_find(&lib->students, id)) {
        printf("  [!] Student ID %s already exists\n", id); return;
    }
    Student *s = (Student*)calloc(1, sizeof(Student));
    strncpy(s->id,   id,   19); s->id[19]   = '\0';
    strncpy(s->name, name, 59); s->name[59] = '\0';
    s->year = year;
    hm_insert(&lib->students, s);
    printf("  [+] Enrolled: %s (%s)  Year %d\n", name, id, year);
}

void library_view_student(Library *lib, const char *id) {
    Student *s = hm_find(&lib->students, id);
    if (!s) { printf("  [!] Student not found: %s\n", id); return; }

    printf("  +------------------------------------------+\n");
    printf("  | ID    : %-32s |\n", s->id);
    printf("  | Name  : %-32s |\n", s->name);
    printf("  | Year  : %-3d                                    |\n", s->year);
    printf("  | Borrowed : %-3d   Fine : Rs %-19.2f |\n", s->borrow_count, s->total_fine);
    printf("  +------------------------------------------+\n");

    if (s->borrow_count > 0) {
        printf("  Active borrows:\n");
        for (int i = 0; i < s->borrow_count; i++)
            printf("    [%s] \"%s\"  due day %d\n",
                   s->active[i].copy_id, s->active[i].book_title, s->active[i].due_day);
    }
    if (s->hist_count > 0) {
        printf("  History:\n");
        for (int i = 0; i < s->hist_count; i++)
            printf("    [%s] \"%s\"  %s\n",
                   s->history[i].copy_id, s->history[i].book_title,
                   s->history[i].returned ? "RETURNED" : "ACTIVE");
    }
}

void library_list_students(Library *lib) {
    hm_print_all(&lib->students);
}

/* ─────────────────── Issue ─────────────────── */

void library_issue_book(Library *lib, const char *student_id, const char *title) {
    Student *s = hm_find(&lib->students, student_id);
    if (!s) { printf("  [!] Student not found\n"); return; }

    if (s->borrow_count >= MAX_BORROW) {
        printf("  [!] %s has reached the borrow limit (%d)\n", student_id, MAX_BORROW);
        return;
    }

    Book *b = avl_search(lib->books, title);
    if (!b) { printf("  [!] Book not found: \"%s\"\n", title); return; }

    if (b->available_copies == 0) {
        printf("  [!] No copies available. Adding %s to waitlist.\n", student_id);
        WaitEntry we;
        strncpy(we.student_id, student_id, 19);
        strncpy(we.book_isbn,  b->isbn,    19);
        we.priority  = s->year;
        we.cgpa_rank = 0;
        wait_push(&lib->waitlist, we);
        return;
    }

    /* find a free copy */
    int ci = -1;
    for (int i = 0; i < b->total_copies; i++)
        if (b->copy_available[i]) { ci = i; break; }

    b->copy_available[ci] = 0;
    b->available_copies--;

    BorrowRecord rec;
    strncpy(rec.book_isbn,  b->isbn,       19);
    strncpy(rec.book_title, b->title,      99);
    strncpy(rec.copy_id,    b->copy_ids[ci], 19);
    rec.issue_day = lib->day;
    rec.due_day   = lib->day + BORROW_DAYS;
    rec.returned  = 0;

    s->active[s->borrow_count++] = rec;
    s->history[s->hist_count % (MAX_BORROW * 4)] = rec;
    s->hist_count++;

    printf("  [OK] Issued \"%s\" (copy %s) to %s\n", title, rec.copy_id, student_id);
    printf("       Due: day %d\n", rec.due_day);
}

/* ─────────────────── Return ─────────────────── */

void library_return_book(Library *lib, const char *student_id, const char *isbn) {
    Student *s = hm_find(&lib->students, student_id);
    if (!s) { printf("  [!] Student not found\n"); return; }

    /* find in active borrows */
    int ai = -1;
    for (int i = 0; i < s->borrow_count; i++)
        if (strcmp(s->active[i].book_isbn, isbn) == 0) { ai = i; break; }

    if (ai < 0) { printf("  [!] No active borrow for ISBN %s\n", isbn); return; }

    BorrowRecord rec = s->active[ai];

    /* mark returned in history */
    for (int i = 0; i < s->hist_count; i++)
        if (strcmp(s->history[i].copy_id, rec.copy_id) == 0)
            s->history[i].returned = 1;

    /* remove from active (shift left) */
    for (int i = ai; i < s->borrow_count - 1; i++)
        s->active[i] = s->active[i + 1];
    s->borrow_count--;

    /* fine */
    int overdue = lib->day - rec.due_day;
    if (overdue > 0) {
        float fine = overdue * FINE_RATE;
        s->total_fine += fine;
        printf("  [!] Overdue by %d day(s). Fine: Rs %.2f\n", overdue, fine);

        FineEntry fe;
        strncpy(fe.student_id,   s->id,   19);
        strncpy(fe.student_name, s->name, 59);
        fe.fine        = s->total_fine;
        fe.days_overdue = overdue;

        /* update or push */
        int found = 0;
        for (int i = 0; i < lib->fines.size; i++)
            if (strcmp(lib->fines.data[i].student_id, s->id) == 0) { found = 1; break; }
        if (found) fine_update(&lib->fines, s->id, s->total_fine);
        else       fine_push(&lib->fines, fe);
    } else {
        printf("  [OK] Returned on time. No fine.\n");
    }

    /* re-stock copy in book */
    Book *b = avl_search(lib->books, rec.book_title);
    if (b) {
        for (int i = 0; i < b->total_copies; i++)
            if (strcmp(b->copy_ids[i], rec.copy_id) == 0) {
                b->copy_available[i] = 1;
                b->available_copies++;
                break;
            }
    }

    printf("  [OK] Returned \"%s\" (copy %s) from %s\n",
           rec.book_title, rec.copy_id, student_id);

    /* notify waitlist */
    if (!wait_empty(&lib->waitlist))
        library_process_waitlist(lib);
}

/* ─────────────────── Waitlist ─────────────────── */

void library_show_waitlist(Library *lib) {
    wait_print(&lib->waitlist);
}

void library_process_waitlist(Library *lib) {
    if (wait_empty(&lib->waitlist)) { printf("  Waitlist is empty.\n"); return; }
    WaitEntry we = wait_pop(&lib->waitlist);
    printf("  [>] Next on waitlist: %s  (ISBN: %s)\n", we.student_id, we.book_isbn);
    printf("  [>] Please collect book at the front desk, %s!\n", we.student_id);
}

/* ─────────────────── Fines ─────────────────── */

void library_pay_fine(Library *lib, const char *student_id, float amount) {
    Student *s = hm_find(&lib->students, student_id);
    if (!s) { printf("  [!] Student not found\n"); return; }
    if (s->total_fine == 0) { printf("  No outstanding fine for %s\n", student_id); return; }
    s->total_fine -= amount;
    if (s->total_fine < 0) s->total_fine = 0;
    fine_update(&lib->fines, student_id, s->total_fine);
    printf("  [OK] Rs %.2f paid. Remaining: Rs %.2f\n", amount, s->total_fine);
}

void library_show_fines(Library *lib) {
    fine_print(&lib->fines);
}

/* ─────────────────── Time ─────────────────── */

void library_advance_day(Library *lib, int days) {
    lib->day += days;
    printf("  [T] Advanced %d day(s). Current day: %d\n", days, lib->day);
}
