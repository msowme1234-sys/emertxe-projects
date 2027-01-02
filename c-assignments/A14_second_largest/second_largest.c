/*DOCUMENTATION
NAME:
SAMPLE I/P:Enter the size of the Array : 4
Enter the elements into the array: 66 22 11 3
SAMPLE O/P:second largest element of the array is 22
DESCRIPTION:  WAP to find 2nd largest element in an array */

#include <stdio.h>

int sec_largest(int [], int);

int main()
{
    int size, ret, i;
    
    //Read size from the user
    printf("Enter the size of the array :");
    scanf("%d", &size);
    
    int arr[size];
    for(i = 0;i < size; i++)
    {
        scanf("%d",&arr[i]);
    }
    
    //Read elements into the array
    
    //funtion call
    ret = sec_largest(arr, size);
    
    printf("Second largest element of the array is %d\n", ret);
}
int sec_largest(int arr[], int size)
{
    int largest = arr[0], i;

    // Find largest
    for(i = 1; i < size; i++)
    {
        if(arr[i] > largest)
        {
            largest = arr[i];
        }
    }

    int small = arr[0];

    // Find smallest
    for(i = 1; i < size; i++)
    {
        if(arr[i] < small)
        {
            small = arr[i];
        }
    }

    int sec_largest = small;

    // Find second largest
    for(i = 0; i < size; i++)
    {
        if(arr[i] < largest && arr[i] > sec_largest)
        {
            sec_largest = arr[i];
        }
    }

    return sec_largest;
}