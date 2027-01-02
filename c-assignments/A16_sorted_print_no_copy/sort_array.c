/*DOCUMENTATION
NAME:
SAMPLE I/P:Enter the size of the Array : 5
Enter the elements into the array: 10 1 3 8 -1
SAMPLE O/P:After sorting: -1 1 3 8 10
Original array values 10 1 3 8 -1
DESCRIPTION: Print the values in sorted order without modifying or copying array */

#include <stdio.h>

void print_sort(int [], int);

int main()
{
    int size, iter;
    
    printf("Enter the size of the array : ");
    scanf("%d", &size);
    
    int arr[size];
    
    printf("Enter the %d elements\n", size);

    for (iter = 0; iter < size; iter++)
    {
        scanf("%d", &arr[iter]);
    }
    
    print_sort(arr, size);

    return 0;
}

void print_sort(int arr[], int size)
{
    int i, j, temp;

    int original[size];

    /* Store original array */
    for(i = 0; i < size; i++)
    {
        original[i] = arr[i];
    }

    /* Sorting array */
    for(i = 0; i < size - 1; i++)
    {
        for(j = i + 1; j < size; j++)
        {
            if(arr[i] > arr[j])
            {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    printf("After sorting: ");

    for(i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\nOriginal array values ");

    for(i = 0; i < size; i++)
    {
        printf("%d ", original[i]);
    }
}