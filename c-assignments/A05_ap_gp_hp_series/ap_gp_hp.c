/*DOCUMENTATION
NAME:sowmeka
SAMPLE I/P:Enter the First Number 'first_num': 2
Enter the Common Difference / Ratio 'ratio': 3
Enter the number of terms 'n_term': 5
SAMPLE O/P:AP = 2, 5, 8, 11, 14
GP = 2, 6, 18, 54, 162
HP = 0.500000, 0.200000, 0.125000, 0.090909, 0.071428
DESCRIPTION: WAP to generate AP, GP, HP series*/

 #include <stdio.h>

int main()
{
    int first_num, ratio, n_term, i;

    // Input
    printf("Enter the First Number 'first_num': ");
    scanf("%d", &first_num);

    printf("Enter the Common Difference / Ratio 'ratio': ");
    scanf("%d", &ratio);

    printf("Enter the number of terms 'n_term': ");
    scanf("%d", &n_term);

    // Validate input
    if (n_term <= 0)
    {
        printf("Invalid input\n");
        return 0;
    }

    // AP
    printf("AP = ");
    int ap = first_num;
    for (i = 1; i <= n_term; i++)
    {
        printf("%d", ap);
        if (i < n_term)
            printf(", ");
        ap = ap + ratio;
    }

    // GP
    printf("\nGP = ");
    int gp = first_num;
    for (i = 1; i <=n_term ; i++)
    {
        printf("%d", gp);
        if (i < n_term)
            printf(", ");
        gp = gp * ratio;
    }

    // HP
    printf("\nHP = ");
    float hp;
    ap = first_num;   // reuse AP values
    for (i = 1; i <= n_term; i++)
    {
        hp = 1.0 / ap;   // type casting to float
        printf("%.6f", hp);
        if (i < n_term)
            printf(", ");
        ap = ap + ratio;
    }

    printf("\n");

    return 0;
}