/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: November 2, 2026
 * Assignment: CIS*2520 F26 Assignment 2 - Question 1: Expression Trees
 *
 * A2Tree_functions.c: the expression tree functions used by main() in A2Tree.c.
 * Do NOT change the names, parameters or return types of the functions below.
 * You may add helper functions (for example for your stack and your queue).
 * A helper called by any function in this file must be defined (and declared,
 * if needed) in this file, not in A2Tree.c or A2Tree.h.
 */

#include "A2Tree.h"
#include <math.h>

/* Prints a token with a single separator shared across recursive calls. */
static void preorder_helper(Node *root, bool *first) {
    if (root == NULL) return;
    if (!*first) putchar(' ');
    fputs(root->data, stdout);
    *first = false;
    preorder_helper(root->left, first);
    preorder_helper(root->right, first);
}

/* Prints the fully parenthesized inorder representation. */
static void inorder_helper(Node *root) {
    if (root == NULL) return;
    if (root->left == NULL && root->right == NULL) {
        fputs(root->data, stdout);
        return;
    }
    putchar('(');
    inorder_helper(root->left);
    fputs(root->data, stdout);
    inorder_helper(root->right);
    putchar(')');
}

/* Pushes a node pointer into the array-backed stack. */
static bool tree_stack_push(Node *stack[], int *top, Node *node) {
    if (*top >= MAX_TOKENS) return false;
    stack[*top] = node;
    ++(*top);
    return true;
}

/* Pops and returns the most recently pushed node pointer (LIFO). */
static Node *tree_stack_pop(Node *stack[], int *top) {
    if (*top <= 0) return NULL;
    --(*top);
    return stack[*top];
}

/* Releases all currently independent roots on the construction stack. */
static void free_stack(Node *stack[], int top) {
    int i;
    for (i = 0; i < top; ++i) free_tree(stack[i]);
}

/* Checks whether the complete tree has values for all its variables. */
static bool variables_defined(Node *root, Variable vars[], int count) {
    int i;
    if (root == NULL) return true;
    if (token_type(root->data) == TOKEN_VARIABLE) {
        for (i = 0; i < count; ++i) {
            if (strcmp(root->data, vars[i].name) == 0) break;
        }
        if (i == count) return false;
    }
    return variables_defined(root->left, vars, count) &&
           variables_defined(root->right, vars, count);
}

/* Evaluates a tree after the separate undefined-variable pass. */
static double evaluate_tree(Node *root, Variable vars[], int count,
                            bool *division_by_zero) {
    int i;
    double left_value, right_value;
    if (root->left == NULL && root->right == NULL) {
        if (token_type(root->data) == TOKEN_NUMBER) return strtod(root->data, NULL);
        for (i = 0; i < count; ++i) {
            if (strcmp(root->data, vars[i].name) == 0) return vars[i].value;
        }
        return 0.0; /* Unreachable after variables_defined(). */
    }
    left_value = evaluate_tree(root->left, vars, count, division_by_zero);
    if (*division_by_zero) return 0.0;
    right_value = evaluate_tree(root->right, vars, count, division_by_zero);
    if (*division_by_zero) return 0.0;
    switch (root->data[0]) {
        case '+': return left_value + right_value;
        case '-': return left_value - right_value;
        case '*': return left_value * right_value;
        case '/':
            if (right_value == 0.0) {
                *division_by_zero = true;
                return 0.0;
            }
            return left_value / right_value;
        default: return 0.0;
    }
}


/**
 * Says what kind of token a string is.
 * A number is exactly Y.YY: one digit, a point and two digits (0.00 to 9.99).
 * A variable is a lower-case x followed by one digit from 1 to 9 (x1 to x9).
 * An operator is one of + - * /.
 * @param token The token, a string without spaces.
 * @return TOKEN_NUMBER, TOKEN_VARIABLE, TOKEN_OPERATOR, or TOKEN_BAD for anything else.
 */
int token_type(const char *token) {
    if (token == NULL) return TOKEN_BAD;
    if (strlen(token) == 4 && isdigit((unsigned char)token[0]) &&
        token[1] == '.' && isdigit((unsigned char)token[2]) &&
        isdigit((unsigned char)token[3])) return TOKEN_NUMBER;
    if (strlen(token) == 2 && token[0] == 'x' &&
        token[1] >= '1' && token[1] <= '9') return TOKEN_VARIABLE;
    if (strlen(token) == 1 && strchr("+-*/", token[0]) != NULL)
        return TOKEN_OPERATOR;
    return TOKEN_BAD;
}

/**
 * Allocates a new node holding a copy of the token. Both children are NULL.
 * @param token The token to copy (at most MAX_TOKEN characters).
 * @return Pointer to the new node, or NULL if memory could not be allocated.
 */
Node *create_node(const char *token) {
    Node *node = malloc(sizeof(*node));
    if (node == NULL) return NULL;
    strcpy(node->data, token);
    node->left = NULL;
    node->right = NULL;
    return node;
}

/**
 * Builds the expression tree of a postfix expression with a LIFO stack. Each
 * item on the stack is a pointer to a tree node (a Node *). The tokens are
 * separated by single spaces, with no space at the start or the end.
 * Do not change expr (it is argv[2]).
 * @param expr The postfix expression.
 * @return The root of the tree, or NULL on a syntax error: a bad token, an
 *         extra space, an operator without two operands, or operands left
 *         over. Before returning NULL, free every node already made.
 */
Node *build_tree(const char *expr) {
    Node *stack[MAX_TOKENS];
    int top = 0;
    size_t pos = 0;
    size_t len;
    char token[MAX_TOKEN + 1];

    if (expr == NULL || expr[0] == '\0') return NULL;
    len = strlen(expr);
    if (expr[0] == ' ' || expr[len - 1] == ' ') return NULL;

    while (pos < len) {
        size_t start = pos;
        size_t token_len;
        int type;
        while (pos < len && expr[pos] != ' ') ++pos;
        token_len = pos - start;
        if (token_len == 0 || token_len > MAX_TOKEN || top >= MAX_TOKENS) {
            free_stack(stack, top);
            return NULL;
        }
        memcpy(token, expr + start, token_len);
        token[token_len] = '\0';
        type = token_type(token);
        if (type == TOKEN_BAD) {
            free_stack(stack, top);
            return NULL;
        }
        if (type == TOKEN_OPERATOR) {
            Node *operator_node;
            if (top < 2) {
                free_stack(stack, top);
                return NULL;
            }
            operator_node = create_node(token);
            if (operator_node == NULL) {
                free_stack(stack, top);
                return NULL;
            }
            /* Pop right before left so the expression's operand order holds. */
            operator_node->right = tree_stack_pop(stack, &top);
            operator_node->left = tree_stack_pop(stack, &top);
            if (!tree_stack_push(stack, &top, operator_node)) {
                free_tree(operator_node);
                free_stack(stack, top);
                return NULL;
            }
        } else {
            Node *leaf = create_node(token);
            if (leaf == NULL) {
                free_stack(stack, top);
                return NULL;
            }
            if (!tree_stack_push(stack, &top, leaf)) {
                free_tree(leaf);
                free_stack(stack, top);
                return NULL;
            }
        }
        if (pos < len) {
            ++pos;
            if (pos == len || expr[pos] == ' ') {
                free_stack(stack, top);
                return NULL;
            }
        }
    }
    if (top != 1) {
        free_stack(stack, top);
        return NULL;
    }
    return stack[0];
}

/**
 * Prints the tree in preorder, one space between tokens and no space at the
 * end. It does not print a newline (main() does).
 * Example: / * + x1 5.12 - x2 7.68 x3
 * @param root The root of the tree.
 */
void print_preorder(Node *root) {
    bool first = true;
    preorder_helper(root, &first);
}

/**
 * Prints the tree in inorder, fully parenthesized, with no spaces: each
 * operator and its two operands are inside one pair of parentheses, and a
 * tree of a single number or variable prints just that token. No newline.
 * Example: (((x1+5.12)*(x2-7.68))/x3)
 * @param root The root of the tree.
 */
void print_inorder(Node *root) {
    inorder_helper(root);
}

/**
 * Prints the tree in level order (level by level from the root down, left to
 * right within a level), one space between tokens and no space at the end,
 * using a queue of node pointers. No newline.
 * Example: / * x3 + - x1 5.12 x2 7.68
 * @param root The root of the tree.
 */
void print_levelorder(Node *root) {
    Node *queue[MAX_TOKENS];
    int front = 0, back = 0;
    bool first = true;
    if (root == NULL) return;
    /* Remove from the front and add children at the back: FIFO order. */
    queue[back++] = root;
    while (front < back) {
        Node *current = queue[front++];
        if (!first) putchar(' ');
        fputs(current->data, stdout);
        first = false;
        if (current->left != NULL) queue[back++] = current->left;
        if (current->right != NULL) queue[back++] = current->right;
    }
}

/**
 * Reads variable values such as "x1=0.25;x2=0.67" (argv[3]) into vars[], in
 * the order they appear. The format is always correct, and each variable
 * appears at most once.
 * @param assignments The string to read.
 * @param vars Array of MAX_VARIABLES variables to fill in.
 * @return The number of variables read.
 */
int read_variables(const char *assignments, Variable vars[]) {
    int count = 0;
    const char *cursor = assignments;
    if (assignments == NULL) return 0;
    while (*cursor != '\0' && count < MAX_VARIABLES) {
        char *end;
        vars[count].name[0] = cursor[0];
        vars[count].name[1] = cursor[1];
        vars[count].name[2] = '\0';
        cursor += 3; /* Skip xN=; the input format is guaranteed. */
        vars[count].value = strtod(cursor, &end);
        ++count;
        if (*end == ';') cursor = end + 1;
        else cursor = end;
    }
    return count;
}

/**
 * Evaluates the tree, in double. First, before any calculation, checks that
 * every variable in the tree is one of the count variables in vars[]
 * (CALC_UNDEFINED if not). Then evaluates the tree; if the right operand of
 * a / is 0, returns CALC_DIV_ZERO.
 * @param root The root of the tree.
 * @param vars The variables read by read_variables().
 * @param count The number of variables in vars[] (0 if there is no argv[3]).
 * @param answer Where the value is stored when the result is CALC_OK.
 * @return CALC_OK, CALC_UNDEFINED or CALC_DIV_ZERO.
 */
int calculate(Node *root, Variable vars[], int count, double *answer) {
    bool division_by_zero = false;
    if (!variables_defined(root, vars, count)) return CALC_UNDEFINED;
    *answer = evaluate_tree(root, vars, count, &division_by_zero);
    return division_by_zero ? CALC_DIV_ZERO : CALC_OK;
}

/**
 * Rounds the answer to two decimals with the rule in the assignment: if the
 * third digit after the decimal point is 5 or more, round up; if it is 4 or
 * less, round down. A negative answer is rounded the same way on its
 * absolute value (-0.625 gives -0.63), and an answer that rounds to zero
 * gives 0.0, never -0.0.
 * @param answer The value from calculate().
 * @return The rounded answer (main() prints it with printf("%4.2f\n", ...)).
 */
double round_answer(double answer) {
    double magnitude = fabs(answer);
    double scaled;
    unsigned long long scaled_integer;
    unsigned long long hundredths;
    unsigned int third_digit;

    if (magnitude == 0.0) return 0.0;
    /* At this magnitude a double cannot preserve cent-level precision. */
    if (!isfinite(magnitude) || magnitude >= 1.0e15) return answer;
    scaled = magnitude * 1000.0;
    scaled_integer = (unsigned long long)scaled;
    third_digit = (unsigned int)(scaled_integer % 10ULL);
    hundredths = scaled_integer / 10ULL;
    if (third_digit >= 5U) ++hundredths;
    magnitude = (double)hundredths / 100.0;
    if (magnitude == 0.0) return 0.0;
    return answer < 0.0 ? -magnitude : magnitude;
}

/**
 * Frees every node of the tree. Does nothing if root is NULL.
 * @param root The root of the tree.
 */
void free_tree(Node *root) {
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}
