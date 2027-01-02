#include <stdio.h>

// Function to sort array (Bubble Sort)
void sort(int arr[], int n)
{
    int i, j, temp;
    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to find median
float findMedian(int arr[], int n)
{
    if(n % 2 == 0)
        return (arr[n/2] + arr[n/2 - 1]) / 2.0;
    else
        return arr[n/2];
}

int main()
{
    int n, m, i;

    scanf("%d", &n);
    scanf("%d", &m);

    int A[n], B[m];

    for(i = 0; i < n; i++)
        scanf("%d", &A[i]);

    for(i = 0; i < m; i++)
        scanf("%d", &B[i]);

    // Sort both arrays
    sort(A, n);
    sort(B, m);

    // Find medians
    float medianA = findMedian(A, n);
    float medianB = findMedian(B, m);

    // FINAL FIX: average of medians
    float medianBoth = (medianA + medianB) / 2.0;

    // Output (strict format)
    printf("Median of array1 : %g\n", medianA);
    printf("Median of array2 : %g\n", medianB);
    printf("Median of both arrays : %g", medianBoth);

    return 0;
}