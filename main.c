#include "double_list.h"

int main(void)
{
doubleList * A = createList();
    pushBack(A,0);
    printList(A);
    pushBack(A,0);
    printList(A);
    pushBack(A,0);
    printList(A);
    pushForward(A,0);
    printList(A);
    pushForward(A,3);
    printList(A);
    pushForward(A,0);
    printList(A);
    pushForward(A,0);
    printList(A);
    int c = sizeOfList(A);
    printf("%d\n",c);
    deliteByValue (A,3);
    printList(A);
    deliteHead(A);
    printList(A);
    deliteTail(A);
    printList(A);
    int b = listTest(A);
    if(b == 0) return 1;
    return 0;
}
