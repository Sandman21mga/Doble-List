#include "double_list.h"
ERROR pushBack(doubleList *list, int data)
{
    node *buffer = malloc(sizeof(node));
    if(buffer == NULL)  return 0;
    else
    {
        buffer->previous = NULL;
        buffer->next = NULL;
        buffer->data = data;
        if(list->tail == NULL)
        {
            list->head = buffer;
        }
        else
        {
            list->tail->previous = buffer;
            buffer->next = list->tail;
        }
        list->tail = buffer;
    }
    return 1;
};
ERROR pushForward(doubleList *list, int data)
{
    node *buffer = malloc(sizeof(node));
    if(buffer == NULL) return 0;
    else
    {
        buffer->previous = NULL;
        buffer->next = NULL;
        buffer->data = data;
        if(list->head == NULL)
        {
            list->tail = buffer;
        }
        else
        {
            list->head->next = buffer;
            buffer->previous = list->head;
        }
        list->head = buffer;
    }
    return 1;
}
doubleList *createList()
{
    doubleList *buffer = malloc(sizeof(doubleList));
    if(buffer == NULL) return NULL;
    buffer->head=NULL;
    buffer->tail=NULL;
    return buffer;
}
void deliteList(doubleList *list)
{
    node *buffer = list->head;
    while (buffer != NULL)
    {
        node *next = buffer->next;
        free(buffer);
        buffer = next;
    }
    buffer = list->tail;
    while (buffer != NULL)
    {
        node *previous = buffer->previous;
        free(buffer);
        buffer = previous;
    }
    free(list);
}
ERROR deliteHead(doubleList *list)
{
    if (list->head != NULL) {
        list->head = list->head->previous;
        free(list->head->next);
        list->head->next = NULL;
        if (list->head == list->tail) list->head = NULL;
    }
    return 1;
}
ERROR deliteTail(doubleList *list)
{
    if (list->tail != NULL) {
        list->tail = list->tail->next;
        free(list->tail->previous);
        list->head->previous = NULL;
        if (list->head == list->tail) list->tail = NULL;
    }
    return 1;
}
ERROR deliteByValue (doubleList *list, int data)
{
    if (!list) {
        return 0;
    }

    node *curr = list->head;
    while (curr && curr->data != data) {
        curr = curr->next;
    }

    if (!curr) {
        return 0;
    }

    if (curr->previous) {
        curr->previous->next = curr->next;
    } else {
        list->head = curr->next;
    }

    if (curr->next) {
        curr->next->previous = curr->previous;
    } else {
        list->tail = curr->previous;
    }
    free(curr);
    return  1;
}
void printList(doubleList *list)
{
    node *current = list->tail;
    while (current != NULL)
    {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}
ERROR listTest(doubleList *list)
{
    int count1 = 0;
    node *current1 = list->tail;

    while (current1 != NULL)
    {
        count1++;
        current1 = current1->next;
    }
    int count2 = 0;
    node *current2 = list->head;

    while (current2 != NULL)
    {
        count2++;
        current2 = current2->previous;
    }
    if((count1 - count2) != 0) return 0;
    else return 1;
}
int sizeOfList(doubleList *list)
{
    int count = 0;
    node *current = list->tail;

    while (current != NULL)
    {
        count++;
        current = current->next;
    }
    return count;
}
