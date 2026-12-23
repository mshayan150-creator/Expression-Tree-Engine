/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: November 2, 2026
 * Assignment: CIS*2520 F26 Assignment 2 - Question 1: Expression Trees
 *
 * A2Tree.c: main() of the program A2Tree.
 *
 * Usage:  ./A2Tree job 'postfix expression' ['variable values']
 *   job is preorder, inorder, levelorder or calculate, for example
 *   ./A2Tree preorder 'x1 5.12 + x2 7.68 - * x3 /'
 *   ./A2Tree calculate 'x1 5.12 + x2 7.68 - * x3 /' 'x1=0.25;x2=0.67;x3=8.46'
 */

#include "A2Tree.h"

/* Runs the requested traversal or calculation and releases the tree. */
int main(int argc, char *argv[]) {
    Node *root;
    Variable vars[MAX_VARIABLES];
    int count = 0;
    int status;
    double answer;

    /* Command errors have priority over all expression errors. */
    if (argc < 2 || (strcmp(argv[1], "preorder") != 0 &&
                     strcmp(argv[1], "inorder") != 0 &&
                     strcmp(argv[1], "levelorder") != 0 &&
                     strcmp(argv[1], "calculate") != 0)) {
        fprintf(stderr, "%s\n", MSG_COMMAND);
        return 1;
    }

    root = argc >= 3 ? build_tree(argv[2]) : NULL;
    if (root == NULL) {
        fprintf(stderr, "%s\n", MSG_SYNTAX);
        return 1;
    }

    if (strcmp(argv[1], "preorder") == 0) {
        print_preorder(root);
        putchar('\n');
    } else if (strcmp(argv[1], "inorder") == 0) {
        print_inorder(root);
        putchar('\n');
    } else if (strcmp(argv[1], "levelorder") == 0) {
        print_levelorder(root);
        putchar('\n');
    } else {
        if (argc >= 4) {
            count = read_variables(argv[3], vars);
        }
        status = calculate(root, vars, count, &answer);
        if (status == CALC_UNDEFINED) {
            fprintf(stderr, "%s\n", MSG_UNDEFINED);
            free_tree(root);
            return 1;
        }
        if (status == CALC_DIV_ZERO) {
            fprintf(stderr, "%s\n", MSG_DIV_ZERO);
            free_tree(root);
            return 1;
        }
        printf("%4.2f\n", round_answer(answer));
    }

    free_tree(root);
    return 0;
}
