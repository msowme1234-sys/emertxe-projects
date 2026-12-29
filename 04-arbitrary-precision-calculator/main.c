#include "apc.h"

int _CRT_glob = 0;

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("usage: ./apc <num1> <operator> <num2>\n");
        printf("example: ./apc 1523 + 4563\n");
        return ERR;
    }

    int sign1, sign2;

    strip_sign(&argv[1], &argv[3], &sign1, &sign2);

    if (check_digits(argv[1]) == ERR)
    {
        printf("Invalid input: operand 1\n");
        return ERR;
    }

    if (check_digits(argv[3]) == ERR)
    {
        printf("Invalid input: operand 2\n");
        return ERR;
    }

    /* Operator must be exactly one character */
    if (argv[2][0] == '\0' || argv[2][1] != '\0')
    {
        printf("Invalid operator\n");
        return ERR;
    }

    char op = argv[2][0];

    if (op != '+' && op != '-' && op != '*' && op != '/')
    {
        printf("Invalid operator\n");
        return ERR;
    }

    Node *h1 = NULL;
    Node *t1 = NULL;

    Node *h2 = NULL;
    Node *t2 = NULL;

    Node *rh = NULL;
    Node *rt = NULL;

    if (build_number(&h1, &t1, argv[1]) == ERR)
    {
        printf("Failed to build operand 1\n");
        return ERR;
    }

    if (build_number(&h2, &t2, argv[3]) == ERR)
    {
        printf("Failed to build operand 2\n");

        destroy_number(h1);

        return ERR;
    }

    switch (op)
    {
        case '+':
        {
            if (sign1 == sign2)
            {
                if (big_add(&h1, &t1, &h2, &t2,
                            &rh, &rt) == ERR)
                {
                    printf("Addition failed\n");

                    destroy_number(h1);
                    destroy_number(h2);

                    return ERR;
                }

                if (sign1 == -1 && !is_all_zero(rh))
                {
                    printf("-");
                }
            }
            else
            {
                int neg = 0;

                if (big_subtract(&h1, &t1, &h2, &t2,
                                 &rh, &rt, &neg) == ERR)
                {
                    printf("Subtraction failed\n");

                    destroy_number(h1);
                    destroy_number(h2);

                    return ERR;
                }

                int cmp = compare_numbers(h1, h2);

                if (cmp > 0 && sign1 == -1)
                {
                    printf("-");
                }
                else if (cmp < 0 && sign2 == -1)
                {
                    printf("-");
                }
            }

            show_number(rh);
            break;
        }

        case '-':
        {
            if (sign1 != sign2)
            {
                if (big_add(&h1, &t1, &h2, &t2,
                            &rh, &rt) == ERR)
                {
                    printf("Addition failed\n");

                    destroy_number(h1);
                    destroy_number(h2);

                    return ERR;
                }

                if (sign1 == -1 && !is_all_zero(rh))
                {
                    printf("-");
                }
            }
            else
            {
                int neg = 0;

                if (big_subtract(&h1, &t1, &h2, &t2,
                                 &rh, &rt, &neg) == ERR)
                {
                    printf("Subtraction failed\n");

                    destroy_number(h1);
                    destroy_number(h2);

                    return ERR;
                }

                if ((sign1 == 1 && neg) ||
                    (sign1 == -1 && !neg))
                {
                    if (!is_all_zero(rh))
                    {
                        printf("-");
                    }
                }
            }

            show_number(rh);
            break;
        }

        case '*':
        {
            if (big_multiply(&h1, &t1, &h2, &t2,
                             &rh, &rt) == ERR)
            {
                printf("Multiplication failed\n");

                destroy_number(h1);
                destroy_number(h2);

                return ERR;
            }

            /* Don't print -0 */
            if (sign1 * sign2 == -1 && !is_all_zero(rh))
            {
                printf("-");
            }

            show_number(rh);
            break;
        }

        case '/':
        {
            if (is_all_zero(h2))
            {
                printf("Error: division by zero\n");

                destroy_number(h1);
                destroy_number(h2);

                return ERR;
            }

            if (big_divide(&h1, &t1, &h2, &t2,
                           &rh, &rt) == ERR)
            {
                printf("Division failed\n");

                destroy_number(h1);
                destroy_number(h2);

                return ERR;
            }

            /* Don't print -0 */
            if (sign1 * sign2 == -1 && !is_all_zero(rh))
            {
                printf("-");
            }

            show_number(rh);
            break;
        }
    }

    /* Free all allocated linked lists */
    destroy_number(h1);
    destroy_number(h2);
    destroy_number(rh);

    return OK;
}