#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "book.h"

Book* book_create(const char *isbn, const char *title,
                  const char *author, const char *genre, int copies) {
    Book *b = (Book*)malloc(sizeof(Book));
    if (!b) return NULL;

    strncpy(b->isbn,   isbn,   MAX_ISBN   - 1); b->isbn[MAX_ISBN-1]     = '\0';
    strncpy(b->title,  title,  MAX_TITLE  - 1); b->title[MAX_TITLE-1]   = '\0';
    strncpy(b->author, author, MAX_AUTHOR - 1); b->author[MAX_AUTHOR-1] = '\0';
    strncpy(b->genre,  genre,  MAX_GENRE  - 1); b->genre[MAX_GENRE-1]   = '\0';

    b->total_copies     = (copies > MAX_COPIES) ? MAX_COPIES : copies;
    b->available_copies = b->total_copies;

    for (int i = 0; i < b->total_copies; i++) {
        snprintf(b->copy_ids[i], MAX_ISBN, "%s-C%d", isbn, i + 1);
        b->copy_available[i] = 1;
    }
    return b;
}

void book_print(const Book *b) {
    printf("  ISBN      : %s\n", b->isbn);
    printf("  Title     : %s\n", b->title);
    printf("  Author    : %s\n", b->author);
    printf("  Genre     : %s\n", b->genre);
    printf("  Available : %d / %d copies\n", b->available_copies, b->total_copies);
}

void book_free(Book *b) {
    free(b);
}
