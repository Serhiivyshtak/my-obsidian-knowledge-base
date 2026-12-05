#include <stdio.h>
#include "algorithms.h"


int main() {
    // int array[] = {12, 3, 43, 234, 5, 43, 1, 343, 14, 767, 34, 45};
    // int arrayLength = sizeof(array) / sizeof(int);

    // printf("%d", linearSearch(array, arrayLength, 1));

    // -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    // CircularQueue queue;

    // int queueInitializationStatus = initializeCircularQueue(&queue, 5);

    // if (queueInitializationStatus) {
    //     return 1;
    // }

    // enqueueToCircular(&queue, 5);
    // enqueueToCircular(&queue, 10);
    // enqueueToCircular(&queue, 15);
    // enqueueToCircular(&queue, 20);
    // enqueueToCircular(&queue, 25);
    
    // printCircularQueue(&queue);

    // dequeueFromCircular(&queue, NULL);
    // dequeueFromCircular(&queue, NULL);
    
    // printCircularQueue(&queue);

    // enqueueToCircular(&queue, 30);
    // enqueueToCircular(&queue, 35);

    // printCircularQueue(&queue);

    // destroyCircularQueue(&queue);


    // -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    LinkedQueue queue;

    initializeLinkedQueue(&queue);

    enqueueToLinked(&queue, 5);
    enqueueToLinked(&queue, 10);
    enqueueToLinked(&queue, 15);
    enqueueToLinked(&queue, 20);
    enqueueToLinked(&queue, 25);

    printLinkedQueue(&queue);

    dequeueFromLinked(&queue, NULL);
    dequeueFromLinked(&queue, NULL);

    printLinkedQueue(&queue);

    enqueueToLinked(&queue, 30);
    enqueueToLinked(&queue, 35);

    printLinkedQueue(&queue);


    // -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    return 0;
}