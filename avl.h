#ifndef AVL_H
#define AVL_H

#include "book.h"

typedef struct AVLNode {
    Book           *book;
    int             height;
    struct AVLNode *left;
    struct AVLNode *right;
} AVLNode;

AVLNode* avl_insert(AVLNode *root, Book *book);
AVLNode* avl_delete(AVLNode *root, const char *title);
Book*    avl_search(AVLNode *root, const char *title);
void     avl_inorder(AVLNode *root);
void     avl_free(AVLNode *root);

#endif
