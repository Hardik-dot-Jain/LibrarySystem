#ifndef BOOK_H
#define BOOK_H

#define MAX_COPIES  10
#define MAX_TITLE   100
#define MAX_AUTHOR  60
#define MAX_ISBN    20
#define MAX_GENRE   30

typedef struct {
    char isbn[MAX_ISBN];
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char genre[MAX_GENRE];
    int  total_copies;
    int  available_copies;
    char copy_ids[MAX_COPIES][MAX_ISBN];
    int  copy_available[MAX_COPIES];
} Book;

Book* book_create(const char *isbn, const char *title,
                  const char *author, const char *genre, int copies);
void  book_print(const Book *b);
void  book_free(Book *b);

#endif
