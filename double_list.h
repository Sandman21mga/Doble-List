#ifndef double_list
#define double_list
#include <stdio.h>
#include <stdlib.h>
typedef enum {OK=1, ERR=0} ERROR;
typedef struct node
{
    int data;
   struct node* previous;
   struct node* next;
} node;

typedef  struct doubleList
{
    node* head;
    node* tail;
} doubleList;

doubleList* createList();
void deliteList(doubleList *list);
ERROR deliteHead(doubleList *list);
ERROR deliteTail(doubleList *list);
ERROR pushBack(doubleList *list, int data);
ERROR pushForward(doubleList *dl, int data);
ERROR deliteByValue (doubleList *list, int data);
void printList(doubleList *list);
ERROR listTest(doubleList *list);
int sizeOfList(doubleList *list);
#endif