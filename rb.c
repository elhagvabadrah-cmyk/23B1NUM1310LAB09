#include "DS.h"

#define RED 1
#define BLACK 0

/*
    Өнгө шалгах
*/
int isRed(Elm *p)
{
    if (p == NULL)
        return 0;

    return p->color == RED;
}

/*
    Хоёр оюутны ID-г харьцуулах
*/
int less(const Student *a, const Student *b)
{
    return strcmp(a->id, b->id) < 0;
}

/*
    Зүүн эргүүлэлт
*/
Elm *rotateLeft(Elm *h)
{
    Elm *x = h->R;

    h->R = x->L;
    x->L = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

/*
    Баруун эргүүлэлт
*/
Elm *rotateRight(Elm *h)
{
    Elm *x = h->L;

    h->L = x->R;
    x->R = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

/*
    Өнгө солих
*/
void flipColors(Elm *h)
{
    if (h == NULL)
        return;

    h->color = !h->color;

    if (h->L != NULL)
        h->L->color = !h->L->color;

    if (h->R != NULL)
        h->R->color = !h->R->color;
}

/*
    Тэнцвэржүүлэх
*/
Elm *fixUp(Elm *h)
{
    if (h == NULL)
        return NULL;

    if (isRed(h->R) && !isRed(h->L))
        h = rotateLeft(h);

    if (isRed(h->L) && isRed(h->L->L))
        h = rotateRight(h);

    if (isRed(h->L) && isRed(h->R))
        flipColors(h);

    return h;
}

/*
    Шинэ элемент үүсгэх
*/
Elm *newNode(const Student *px)
{
    Elm *p = malloc(sizeof(Elm));

    if (p == NULL)
        return NULL;

    p->x = *px;
    p->color = RED;
    p->L = NULL;
    p->R = NULL;

    return p;
}

/*
    Оруулах туслах функц
*/
Elm *insertNode(Elm *h, const Student *px)
{
    if (h == NULL)
        return newNode(px);

    if (less(px, &h->x)) {
        h->L = insertNode(h->L, px);
    }
    else if (less(&h->x, px)) {
        h->R = insertNode(h->R, px);
    }
    else {
        h->x = *px;
    }

    return fixUp(h);
}

/*
    PUT
*/
void rb_put(RBT *ptree, const Student *px)
{
    ptree->root = insertNode(ptree->root, px);

    if (ptree->root != NULL)
        ptree->root->color = BLACK;
}

/*
    GET
*/
Elm *rb_get(const RBT *ptree, const char id[])
{
    Elm *p = ptree->root;

    while (p != NULL) {
        int cmp = strcmp(id, p->x.id);

        if (cmp < 0)
            p = p->L;

        else if (cmp > 0)
            p = p->R;

        else
            return p;
    }

    return NULL;
}

/*
    Устгахын өмнөх зүүн тэнцвэржүүлэлт
*/
Elm *moveRedLeft(Elm *h)
{
    flipColors(h);

    if (h->R != NULL && isRed(h->R->L)) {
        h->R = rotateRight(h->R);
        h = rotateLeft(h);
        flipColors(h);
    }

    return h;
}

/*
    Устгахын өмнөх баруун тэнцвэржүүлэлт
*/
Elm *moveRedRight(Elm *h)
{
    flipColors(h);

    if (h->L != NULL && isRed(h->L->L)) {
        h = rotateRight(h);
        flipColors(h);
    }

    return h;
}

/*
    Хамгийн бага элементийг олох
*/
Elm *minNode(Elm *h)
{
    while (h != NULL && h->L != NULL)
        h = h->L;

    return h;
}

/*
    Хамгийн бага элементийг устгах
*/
Elm *deleteMin(Elm *h)
{
    if (h == NULL)
        return NULL;

    if (h->L == NULL) {
        free(h);
        return NULL;
    }

    if (!isRed(h->L) && !isRed(h->L->L))
        h = moveRedLeft(h);

    h->L = deleteMin(h->L);

    return fixUp(h);
}

/*
    ID-аар устгах туслах функц
*/
Elm *deleteNode(Elm *h, const char id[])
{
    if (h == NULL)
        return NULL;

    if (strcmp(id, h->x.id) < 0) {

        if (h->L != NULL) {
            if (!isRed(h->L) && !isRed(h->L->L))
                h = moveRedLeft(h);

            h->L = deleteNode(h->L, id);
        }

    }
    else {

        if (isRed(h->L))
            h = rotateRight(h);

        if (strcmp(id, h->x.id) == 0 && h->R == NULL) {
            free(h);
            return NULL;
        }

        if (h->R != NULL) {

            if (!isRed(h->R) && !isRed(h->R->L))
                h = moveRedRight(h);

            if (strcmp(id, h->x.id) == 0) {

                Elm *m = minNode(h->R);

                h->x = m->x;

                h->R = deleteMin(h->R);

            }
            else {
                h->R = deleteNode(h->R, id);
            }
        }
    }

    return fixUp(h);
}

/*
    DEL
*/
void rb_del(RBT *ptree, const char id[])
{
    if (ptree->root == NULL)
        return;

    if (rb_get(ptree, id) == NULL)
        return;

    if (!isRed(ptree->root->L) &&
        !isRed(ptree->root->R)) {

        ptree->root->color = RED;
    }

    ptree->root = deleteNode(ptree->root, id);

    if (ptree->root != NULL)
        ptree->root->color = BLACK;
}

/*
    Хэвлэх
*/
void print(Elm *p)
{
    if (p)
        printf("%s %s %d %.1f\n",
               p->x.name,
               p->x.id,
               p->x.age,
               p->x.gpa);
    else
        printf("None\n");
}