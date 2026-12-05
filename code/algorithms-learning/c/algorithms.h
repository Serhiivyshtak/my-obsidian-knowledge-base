#ifndef ALGORITHMS_H
    #define ALGORITHMS_H


    // -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    typedef struct {
        int* items;
        int capacity;
        int front;
        int size;
    } CircularQueue;

    int initializeCircularQueue(CircularQueue* queue, int queueCapacity);
    void destroyCircularQueue(CircularQueue* queue);
    int enqueueToCircular(CircularQueue* queue, int newItem);
    int dequeueFromCircular(CircularQueue* queue, int* removedItem);
    void printCircularQueue(CircularQueue* queue);


    // -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    typedef struct LinkedQueueNode {
        int data;
        struct LinkedQueueNode* pointerToNext;
    } LinkedQueueNode;

    typedef struct {
        LinkedQueueNode* pointerToHead;
        LinkedQueueNode* pointerToTail;
    } LinkedQueue;

    int initializeLinkedQueue(LinkedQueue* queue);
    int enqueueToLinked(LinkedQueue* queue, int newItem);
    int dequeueFromLinked(LinkedQueue* queue, int* removedItem);
    void printLinkedQueue(LinkedQueue* queue);


    // -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    int linearSearch(int array[], int arrayLength, int searchedItem);
    int binarySearch(int array[], int arrayLength, int searchedItem);
#endif