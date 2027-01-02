/*DOCUMENTATION
NAME:
SAMPLE I/P:Enter the size of the Array : 4
Enter the elements into the array: 66 22 11 3
SAMPLE O/P:Third largest element of the array is 11
DESCRIPTION:  WAP to find 3rd largest element in an array */

#include <stdio.h>

int third_largest(int [], int);

int main()
{
    int size, ret;
    
    //Read size from the user
    printf("Enter the size of the array :");
    scanf("%d", &size);
    
    int arr[size];
    for(int i=0;i<size;i++)
    {
       // printf("Enter the elements into the array:\n");
        scanf("%d",&arr[i]);
    }
    
    //funtion call
    ret = third_largest(arr, size);
    printf("Third largest element of the array is %d\n", ret);
    return 0;
}
int third_largest(int arr[],int size)
{
    int largest=arr[0],i;
    for(i=1;i<size;i++)
    {
        if(arr[i]>largest)
        {
            largest = arr[i];
        }
    }
        int small=arr[0];
        for(i=1;i<size;i++)
        {
            if(arr[i]<small)
            {
                small=arr[i];
            }
        }
             int second_largest=small;
             for(i = 0; i < size; i++)
             {
                 if(arr[i]<largest && arr[i]>second_largest)
                 {
                     second_largest=arr[i];
                 }
             }
                 int third_largest=small;
                 for(i = 0; i < size; i++)
                 {
                     if(arr[i]<second_largest && arr[i]>third_largest)
                     {
                         third_largest=arr[i];
                     }
                 }
      return third_largest;               
}