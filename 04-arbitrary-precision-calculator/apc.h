#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define OK 0
#define ERR -1

typedef struct Digit
{
    int val;
    struct Digit *prev;
    struct Digit *next;
} Node;

// validation
int check_digits(char *str);

// building list from text
int build_number(Node **head, Node **tail, char *str);
void strip_sign(char **op1, char **op2, int *sign1, int *sign2);

// insert
int add_back(Node **head, Node **tail, int val);
int add_front(Node **head, Node **tail, int val);

// arithmetic
int big_add(Node **h1, Node **t1, Node **h2, Node **t2, Node **rh, Node **rt);
int compare_numbers(Node *h1, Node *h2);
int big_subtract(Node **h1, Node **t1, Node **h2, Node **t2, Node **rh, Node **rt, int *neg);
int big_multiply(Node **h1, Node **t1, Node **h2, Node **t2, Node **rh, Node **rt);
int pad_zeros(Node **head, Node **tail, int count);
void destroy_number(Node *head);
int big_divide(Node **h1, Node **t1, Node **h2, Node **t2, Node **rh, Node **rt);

// display
void show_number(Node *head);
int is_all_zero(Node *head);

#endif