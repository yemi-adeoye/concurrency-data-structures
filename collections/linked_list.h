
#ifndef CONCURRENCY_101_LINKED_LIST_H
#define CONCURRENCY_101_LINKED_LIST_H
#include <stdlib.h>

typedef int( *Comparator)(void *a, void *b);
typedef void (*Printer)(void *data);
typedef void (*Destroyer)(void *data);

typedef struct Node {
    void *data;
    struct Node *next;
}Node;

typedef struct LinkedList {
    Node *head;
    size_t size;
    Comparator compare;
    Printer printer;
    Destroyer destroyer;

}LinkedList;

void *linked_list_init(Destroyer destroyer, Comparator comparator, Printer printer);

void *linked_list_add(LinkedList *list, void *data);

void linked_list_print(const LinkedList *list);

int linked_list_remove(LinkedList *list, void *data);
#endif //CONCURRENCY_101_LINKED_LIST_H
