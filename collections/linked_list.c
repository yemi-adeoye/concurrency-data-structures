
#include <stdlib.h>
#include <stdio.h>

#include "linked_list.h"


void *linked_list_init(const Destroyer destroyer, const Comparator comparator, const Printer printer) {
    LinkedList *linked_list = malloc(sizeof(LinkedList));

    if (linked_list == NULL) {
        return NULL;
    }
    linked_list->size = 0;
    linked_list->destroyer = destroyer;
    linked_list->compare = comparator;
    linked_list->printer = printer;
    return linked_list;
}

static void *node_init(void *data) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL) {
        return NULL;
    }
    node->data = data;
    node->next = NULL;
    return node;
}

void *linked_list_add(LinkedList*list, void *data) {
    if (list->head == NULL) {
        list->head = node_init(data);
        list->size++;
        return data;
    }
    Node *current = list->head;

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = node_init(data);

    list->size++;

    return data;

}

int linked_list_remove(LinkedList *list, void *data) {
    if (list->head == NULL) {
        return -1;
    }

    if (list->compare(list->head->data , data) == 0) {
        Node *to_remove = list->head;

        // free memory
        list->head = list->head->next;

        list->size--;
        return 0;
    }

    Node *current = list->head;
    Node *prev = list->head;

    while (current != NULL) {
        if (list->compare(current->data, data) == 0){
            prev->next = current->next;
            // free(current);
            list->size--;
            return 0;
        }
        prev = current;
        current = current->next;
    }

    return -1;

}

void linked_list_print(const LinkedList *list) {
    const Node *current = list->head;

    printf("LinkedList [");
    while (current != NULL) {
        list->printer(current->data);
        current = current->next;
    }
    printf("]\n");
}