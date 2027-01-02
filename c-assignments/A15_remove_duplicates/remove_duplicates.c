/*DOCUMENTATION
NAME:
SAMPLE I/P:Enter the size of the Array : 5
Enter the elements into the array: 5 1 3 1 5
SAMPLE O/P:Third largest element of the array is 5 1 3
DESCRIPTION:   WAP to remove duplicate elements in a given array */

#include <stdio.h>

void fun(int arr1[], int size, int arr2[], int *new_size);

int main()
{
    int size, i;

    printf("Enter the size: ");
    scanf("%d", &size);

    int arr1[size], arr2[size];

    printf("Enter elements into the array: ");

    for(i = 0; i < size; i++)
    {
        scanf("%d", &arr1[i]);
    }

    int new_size = 0;

    fun(arr1, size, arr2, &new_size);

    printf("After removing duplicates: ");

    for(i = 0; i < new_size; i++)
    {
        printf("%d ", arr2[i]);
    }

    return 0;
}

void fun(int arr1[], int size, int arr2[], int *new_size)
{
    int i, j, found;

    for(i = 0; i < size; i++)
    {
        found = 0;

        for(j = 0; j < *new_size; j++)
        {
            if(arr1[i] == arr2[j])
            {
                found = 1;
                break;
            }
        }

        if(found == 0)
        {
            arr2[*new_size] = arr1[i];
            (*new_size)++;
        }
    }
}
