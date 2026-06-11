#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl.h"

/* ---------- helpers ---------- */
static int height(AVLNode *n)         { return n ? n->height : 0; }
static int max2(int a, int b)         { return a > b ? a : b; }
static int bf(AVLNode *n)             { return n ? height(n->left) - height(n->right) : 0; }
static void upd(AVLNode *n)           { if (n) n->height = 1 + max2(height(n->left), height(n->right)); }

static AVLNode* newnode(Book *b) {
    AVLNode *n = (AVLNode*)malloc(sizeof(AVLNode));
    n->book   = b;
    n->height = 1;
    n->left   = n->right = NULL;
    return n;
}

/* ---------- rotations ---------- */
static AVLNode* rot_right(AVLNode *y) {
    AVLNode *x = y->left, *T = x->right;
    x->right = y; y->left = T;
    upd(y); upd(x);
    return x;
}

static AVLNode* rot_left(AVLNode *x) {
    AVLNode *y = x->right, *T = y->left;
    y->left = x; x->right = T;
    upd(x); upd(y);
    return y;
}

static AVLNode* rebalance(AVLNode *n) {
    upd(n);
    int b = bf(n);
    if (b >  1 && bf(n->left)  >= 0) return rot_right(n);
    if (b >  1 && bf(n->left)  <  0) { n->left  = rot_left(n->left);  return rot_right(n); }
    if (b < -1 && bf(n->right) <= 0) return rot_left(n);
    if (b < -1 && bf(n->right) >  0) { n->right = rot_right(n->right); return rot_left(n); }
    return n;
}

/* ---------- public API ---------- */
AVLNode* avl_insert(AVLNode *root, Book *book) {
    if (!root) return newnode(book);
    int c = strcasecmp(book->title, root->book->title);
    if      (c < 0) root->left  = avl_insert(root->left,  book);
    else if (c > 0) root->right = avl_insert(root->right, book);
    else            root->book  = book;          /* update duplicate */
    return rebalance(root);
}

static AVLNode* min_node(AVLNode *n) { while (n->left) n = n->left; return n; }

AVLNode* avl_delete(AVLNode *root, const char *title) {
    if (!root) return NULL;
    int c = strcasecmp(title, root->book->title);
    if      (c < 0) root->left  = avl_delete(root->left,  title);
    else if (c > 0) root->right = avl_delete(root->right, title);
    else {
        if (!root->left || !root->right) {
            AVLNode *tmp = root->left ? root->left : root->right;
            free(root);
            return tmp;
        }
        AVLNode *s = min_node(root->right);
        root->book  = s->book;
        root->right = avl_delete(root->right, s->book->title);
    }
    return rebalance(root);
}

Book* avl_search(AVLNode *root, const char *title) {
    if (!root) return NULL;
    int c = strcasecmp(title, root->book->title);
    if (c == 0) return root->book;
    return c < 0 ? avl_search(root->left, title) : avl_search(root->right, title);
}

void avl_inorder(AVLNode *root) {
    if (!root) return;
    avl_inorder(root->left);
    printf("  %-20s %-40s %-25s  %d/%d\n",
           root->book->isbn, root->book->title,
           root->book->author,
           root->book->available_copies, root->book->total_copies);
    avl_inorder(root->right);
}

void avl_free(AVLNode *root) {
    if (!root) return;
    avl_free(root->left);
    avl_free(root->right);
    free(root);
}
