# Linked List

A **linked list** is a linear [[Data Structures & Algorithms|data structure]] in computer science consisting of a sequence of individual elements called **nodes**. Unlike conventional arrays, the logical order of elements in a linked list is not determined by their physical placement in memory. Instead, nodes are stored in non-contiguous memory locations and are connected sequentially using explicit references, commonly referred to as **links** or **pointers**. Because of this architecture, linked lists are frequently used as the underlying mechanism to implement higher-level abstract data types such as **stacks**, **queues**, **associative arrays** etc.

## Core Architecture and Terminology

Each fundamental unit in a basic linked list is a **node**, which contains two primary components: the **data** (or payload) and a **link** containing the memory address of the next node in the sequence. 

* **Head Node and List Handle:** The entry point to a linked list is the first node, known as the **head node**. Because a reference to the head node provides sequential access to the entire structure, this pointer is often called the **list handle** or list address. In certain implementations, a list handle may consist of two pointers referencing both the first and the last nodes.
* **Null Reference:** In a standard linear linked list, the link field of the final node contains a **null reference** (such as `NULL` or `nil`), which serves as a terminator indicating that no further nodes exist in the sequence.
* **Empty Lists:** An **empty list** contains zero data records. In standard implementations, this means the head pointer is null and zero nodes exist; in implementations utilizing sentinel nodes, an empty list contains only the sentinel nodes.

## Structural Variants

Linked lists can be adapted into several structural variations depending on algorithmic requirements, and these design choices can be combined arbitrarily:

* **Singly Linked List:** The most basic form, where each node holds a data value and a single `next` pointer referencing the subsequent node. Traversal is strictly unidirectional, moving from the head toward the tail.
* **Doubly Linked List:** Each node contains two link fields alongside its data: a `next` (forward) pointer to the subsequent node and a `prev` (backward) pointer to the preceding node. This enables bidirectional traversal and simplifies node removal. Modern operating systems frequently use doubly linked lists to track active processes and threads. A memory-saving variation called **XOR-linking** achieves bidirectional traversal using a single link field by storing bitwise XOR combinations of adjacent node addresses, though it requires low-level bit manipulation on memory addresses.
* **Multiply Linked List:** Each node contains two or more link fields, where each link connects the same set of data records in a different logical order (for example, sorting records simultaneously by name, department, and date of birth).
* **Circular Linked List:** Instead of terminating with a null reference, the `next` pointer of the final node points back to the first node, forming a closed loop. In a **circular doubly linked list**, the first node's `prev` pointer also points to the final node.
* **Sentinel Nodes:** Implementations may include an extra dummy node, known as a **sentinel node**, before the first data node, after the last data node, or both. Sentinels guarantee that every list always has a valid first and last node, eliminating edge-case checks for null pointers and simplifying list-manipulation algorithms.
* **Hash Linking:** Rather than storing pointers inside node structures, data records are placed in an array and referenced by index, while the link fields are stored in a parallel array using matching indices.

## Linked Lists vs. Arrays and Dynamic Arrays

Choosing between linked lists and contiguous array structures involves significant architectural tradeoffs regarding memory layout, access patterns, and algorithmic time complexity.

### Algorithmic and Memory Tradeoffs

* **Insertion and Deletion:** Linked lists excel at structural mutations. Once a pointer to the target location is obtained, inserting or deleting a node requires only $O(1)$ constant-time pointer reassignments, without shifting other elements or reallocating memory. Conversely, inserting or deleting in the middle of a **dynamic array** requires shifting half of the elements on average ($O(n)$) to preserve memory contiguity. Furthermore, linked lists can grow arbitrarily until total system memory is exhausted, whereas dynamic arrays must periodically execute expensive reallocation and copy operations when their reserved capacity is exceeded.
* **Access Time and Cache Locality:** Arrays and dynamic arrays support $O(1)$ **random access** via direct index calculation. Linked lists only support **sequential access**; locating an element by index requires traversing from the head node in $O(n)$ linear time. Additionally, because array elements occupy adjacent memory addresses, arrays exhibit superior **cache locality** and hardware pipelining efficiency compared to linked lists, whose nodes may be scattered across heap memory.
* **Memory Overhead and Allocation:** Linked lists incur per-node memory overhead to store link pointers. For small data types like characters or booleans, pointer storage can exceed the size of the payload data by a factor of two or more. Allocating memory individually for each node via a standard allocator can also be slow and cause fragmentation, a bottleneck typically mitigated using **memory pools**. Hybrid designs like **unrolled linked lists** (storing multiple elements per node) and **CDR coding** help reduce pointer overhead and improve cache performance.
---
*Sources:*
- *Wikipedia article [Linked list](https://en.wikipedia.org/wiki/Linked_list)*
- *GeeksforGeeks article [Linked List Data Structure](https://www.geeksforgeeks.org/dsa/linked-list-data-structure/)*