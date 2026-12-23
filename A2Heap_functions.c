/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: November 2, 2026
 * Assignment: CIS*2520 F26 Assignment 2 - Question 2: Job Scheduler (Max-Heap), A2Heap
 *
 * A2Heap_functions.c: reading the command lines and the array max-heap,
 * used by main() in A2Heap.c.
 * Do NOT change the names, parameters or return types of the functions below.
 * You may add helper functions. A helper called by any function in this file
 * must be defined (and declared, if needed) in this file, not in A2Heap.c or
 * A2Heap.h.
 */

#include "A2Heap.h"


/**
 * Reads one line of the command file. The file always has the right format:
 * each line is one of these, with one space between the words:
 *     INSERT id priority    (id: 1 to MAX_ID letters or digits;
 *                            priority: 0 to 99)
 *     REMOVE
 *     PEEK
 * @param line The line, as read by fgets() (it may end with '\n').
 * @param id Where the id is copied for INSERT (room for MAX_ID + 1 chars).
 * @param priority Where the priority is stored for INSERT.
 * @return CMD_INSERT, CMD_REMOVE or CMD_PEEK.
 */
int parse_line(const char *line, char id[], int *priority) {
    if (strncmp(line, "INSERT ", 7) == 0) {
        (void)sscanf(line + 7, "%8s %d", id, priority);
        return CMD_INSERT;
    }
    if (strncmp(line, "REMOVE", 6) == 0) return CMD_REMOVE;
    return CMD_PEEK;
}

/**
 * Allocates an empty heap (size 0).
 * @return Pointer to the new heap, or NULL if memory could not be allocated.
 */
Heap *create_heap(void) {
    Heap *heap = malloc(sizeof(*heap));
    if (heap != NULL) heap->size = 0;
    return heap;
}

/**
 * @param i An index in the heap array (i > 0).
 * @return The index of the parent of node i: (i - 1) / 2, rounded down.
 */
int parent_index(int i) {
    return (i - 1) / 2;
}

/**
 * @param i An index in the heap array.
 * @return The index of the left child of node i: 2i + 1.
 */
int left_index(int i) {
    return 2 * i + 1;
}

/**
 * @param i An index in the heap array.
 * @return The index of the right child of node i: 2i + 2.
 */
int right_index(int i) {
    return 2 * i + 2;
}

/**
 * Swaps two jobs (their ids and priorities).
 * @param a, b Pointers to the two jobs.
 */
void swap_jobs(Job *a, Job *b) {
    Job temporary = *a;
    *a = *b;
    *b = temporary;
}

/**
 * Upheap: moves the job at index i up, swapping it with its parent while
 * its priority is STRICTLY greater than the parent's. A job equal to its
 * parent stays where it is.
 * @param heap The heap.
 * @param i The index of the job to move up.
 */
void upheap(Heap *heap, int i) {
    while (i > 0) {
        int parent = parent_index(i);
        if (heap->jobs[i].priority <= heap->jobs[parent].priority) break;
        swap_jobs(&heap->jobs[i], &heap->jobs[parent]);
        i = parent;
    }
}

/**
 * Downheap: moves the job at index i down. A child exists only if its index
 * is less than heap->size. While the larger child's priority is STRICTLY
 * greater than the job's, swap the job with that child and continue from
 * the child's index. If both children have the same priority and it is
 * greater than the job's, use the left child.
 * @param heap The heap.
 * @param i The index of the job to move down.
 */
void downheap(Heap *heap, int i) {
    while (left_index(i) < heap->size) {
        int left = left_index(i);
        int right = right_index(i);
        int larger = left;
        if (right < heap->size &&
            heap->jobs[right].priority > heap->jobs[left].priority)
            larger = right;
        if (heap->jobs[larger].priority <= heap->jobs[i].priority) break;
        swap_jobs(&heap->jobs[i], &heap->jobs[larger]);
        i = larger;
    }
}

/**
 * Inserts a job: puts it at the end of the array, then upheaps it.
 * @param heap The heap.
 * @param id The job id (copied into the heap).
 * @param priority The job priority.
 * @return true, or false if the heap already holds MAX_JOBS jobs.
 */
bool insert_job(Heap *heap, const char *id, int priority) {
    int index;
    if (heap == NULL || heap->size >= MAX_JOBS) return false;
    index = heap->size++;
    strcpy(heap->jobs[index].id, id);
    heap->jobs[index].priority = priority;
    upheap(heap, index);
    return true;
}

/**
 * Removes the job at the root: copies it into *removed, moves the last job
 * of the array to the root, and downheaps it.
 * @param heap The heap.
 * @param removed Where the removed job is copied.
 * @return true, or false if the heap is empty (then *removed is unchanged).
 */
bool remove_max(Heap *heap, Job *removed) {
    if (heap == NULL || heap->size == 0 || removed == NULL) return false;
    *removed = heap->jobs[0];
    --heap->size;
    if (heap->size > 0) {
        heap->jobs[0] = heap->jobs[heap->size];
        downheap(heap, 0);
    }
    return true;
}

/**
 * Copies the job at the root into *top without removing it.
 * @param heap The heap.
 * @param top Where the job is copied.
 * @return true, or false if the heap is empty (then *top is unchanged).
 */
bool peek_max(const Heap *heap, Job *top) {
    if (heap == NULL || heap->size == 0 || top == NULL) return false;
    *top = heap->jobs[0];
    return true;
}

/**
 * Prints the heap array: the line "HEAP n" (n = number of jobs), then one
 * line "[i] id priority" for each index i from 0 to n - 1, for example:
 *     HEAP 2
 *     [0] compile 90
 *     [1] backup 40
 * @param heap The heap.
 */
void print_heap(const Heap *heap) {
    int i;
    if (heap == NULL) return;
    printf("HEAP %d\n", heap->size);
    for (i = 0; i < heap->size; ++i)
        printf("[%d] %s %d\n", i, heap->jobs[i].id,
               heap->jobs[i].priority);
}

/**
 * Frees the heap. Does nothing if heap is NULL.
 * @param heap The heap.
 */
void free_heap(Heap *heap) {
    free(heap);
}
