/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: November 2, 2026
 * Assignment: CIS*2520 F26 Assignment 2 - Question 2: Job Scheduler (Max-Heap), A2Heap
 *
 * A2Heap.h: constants, structures and function prototypes for Question 2.
 *
 * This file is the instructor's. Fill in the name block above ONLY.
 * Do not change anything below it: do not add libraries, #defines,
 * prototypes or helper functions here. The grader compiles your code with
 * the instructor's copy of this file, so anything you add here is lost and
 * code that needs it will not compile. #include any other library in the
 * .c file that needs it, and put helper functions in A2Heap_functions.c.
 */

#ifndef A2HEAP_H
#define A2HEAP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_ID 8           /* a job id has 1 to 8 letters or digits */
#define MAX_PRIORITY 99    /* a priority is 0 to 99 */
#define MAX_JOBS 100       /* the heap never holds more than 100 jobs at a time */
#define MAX_LINE 80        /* a line of the command file has at most 80 characters */

/* Commands returned by parse_line() */
#define CMD_INSERT 1
#define CMD_REMOVE 2
#define CMD_PEEK 3

/* The error message: fprintf(stderr, MSG_NO_FILE); */
#define MSG_NO_FILE "Error: cannot open the command file.\n"

/* A job waiting to run */
typedef struct Job {
    char id[MAX_ID + 1];   /* the job id + '\0' */
    int priority;          /* 0 to 99; larger runs first */
} Job;

/* A max-heap of jobs stored in an array: the root is jobs[0] */
typedef struct Heap {
    Job jobs[MAX_JOBS];    /* the array */
    int size;              /* number of jobs in the heap */
} Heap;

/* Function prototypes (descriptions are in A2Heap_functions.c) */
int parse_line(const char *line, char id[], int *priority);
Heap *create_heap(void);
int parent_index(int i);
int left_index(int i);
int right_index(int i);
void swap_jobs(Job *a, Job *b);
void upheap(Heap *heap, int i);
void downheap(Heap *heap, int i);
bool insert_job(Heap *heap, const char *id, int priority);
bool remove_max(Heap *heap, Job *removed);
bool peek_max(const Heap *heap, Job *top);
void print_heap(const Heap *heap);
void free_heap(Heap *heap);

#endif
