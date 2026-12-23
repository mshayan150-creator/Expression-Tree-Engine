/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: November 2, 2026
 * Assignment: CIS*2520 F26 Assignment 2 - Question 1: Expression Trees
 *
 * A2Tree.h: constants, structures and function prototypes for Question 1.
 *
 * This file is the instructor's. Fill in the name block above ONLY.
 * Do not change anything below it: do not add libraries, #defines,
 * prototypes or helper functions here. The grader compiles your code with
 * the instructor's copy of this file, so anything you add here is lost and
 * code that needs it will not compile. #include any other library in the
 * .c file that needs it, and put helper functions in A2Tree_functions.c.
 */

#ifndef A2TREE_H
#define A2TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_TOKEN 4        /* longest token: a number such as 5.12 */
#define MAX_TOKENS 40      /* the expression never has more than 40 tokens */
#define MAX_VARIABLES 9    /* x1 to x9 */

/* Token types returned by token_type() */
#define TOKEN_BAD 0
#define TOKEN_NUMBER 1
#define TOKEN_VARIABLE 2
#define TOKEN_OPERATOR 3

/* Results returned by calculate() */
#define CALC_OK 0
#define CALC_UNDEFINED 1
#define CALC_DIV_ZERO 2

/* The four error messages: fprintf(stderr, "%s\n", MSG_SYNTAX); */
#define MSG_COMMAND "Error: unknown command."
#define MSG_SYNTAX "Error: syntax error."
#define MSG_DIV_ZERO "Error: division by zero."
#define MSG_UNDEFINED "Error: undefined argument."

/* A node of the expression tree */
typedef struct Node {
    char data[MAX_TOKEN + 1];   /* the token, e.g. "x1", "5.12" or "+" */
    struct Node *left;
    struct Node *right;
} Node;

/* A variable and its value, read from argv[3] */
typedef struct Variable {
    char name[3];               /* "x1" to "x9" */
    double value;
} Variable;

/* Function prototypes (descriptions are in A2Tree_functions.c) */
int token_type(const char *token);
Node *create_node(const char *token);
Node *build_tree(const char *expr);
void print_preorder(Node *root);
void print_inorder(Node *root);
void print_levelorder(Node *root);
int read_variables(const char *assignments, Variable vars[]);
int calculate(Node *root, Variable vars[], int count, double *answer);
double round_answer(double answer);
void free_tree(Node *root);

#endif
