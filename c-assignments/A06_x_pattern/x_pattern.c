/*DOCUMENTATION
NAME:
SAMPLE I/P:Enter the number: 4
SAMPLE O/P:1  4
            23
            23
           1  4
DESCRIPTION: WAP to print the numbers in X format as shown below*/

#include <stdio.h>

int main() {
    int n, i, j;

    printf("Enter the number:\n");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {

            if(i == j) {
                printf("%d", i + 1);
            }
            else if(i + j == n - 1) {
                printf("%d", n - i);
            }
            else {
                printf("_");
            }

        }
        printf("\n");
    }

    return 0;
}