/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: November 2, 2026
 * Assignment: CIS*2520 F26 Assignment 2 - Question 2: Job Scheduler (Max-Heap), A2Heap
 *
 * A2Heap.c: main() of the program A2Heap.
 *
 * Usage:  ./A2Heap commandfile
 *   for example  ./A2Heap jobs.txt
 * Do not hard-code the file name or its location: the program must also
 * work for a file in another folder, e.g.  ./A2Heap tests/jobs.txt
 */

#include "A2Heap.h"

/* Processes the command file, then prints and frees the final heap. */
int main(int argc, char *argv[]) {
    FILE *command_file;
    Heap *heap;
    char line[MAX_LINE + 2];

    if (argc < 2 || (command_file = fopen(argv[1], "r")) == NULL) {
        fprintf(stderr, MSG_NO_FILE);
        return 1;
    }
    heap = create_heap();
    if (heap == NULL) {
        fclose(command_file);
        return 1;
    }

    while (fgets(line, sizeof(line), command_file) != NULL) {
        char id[MAX_ID + 1] = "";
        int priority = 0;
        int command = parse_line(line, id, &priority);
        Job job;
        if (command == CMD_INSERT) {
            (void)insert_job(heap, id, priority);
        } else if (command == CMD_REMOVE) {
            if (remove_max(heap, &job))
                printf("REMOVE %s %d\n", job.id, job.priority);
            else
                puts("REMOVE empty");
        } else {
            if (peek_max(heap, &job))
                printf("PEEK %s %d\n", job.id, job.priority);
            else
                puts("PEEK empty");
        }
    }
    fclose(command_file);
    print_heap(heap);
    free_heap(heap);
    return 0;
}
