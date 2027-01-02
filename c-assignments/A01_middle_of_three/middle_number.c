/* DOCUMENTATION
NAME:sowmeka
DATE:03/04/2026
SAMPLE I/P: 20 50 15
SAMPLE O/P: The middle number is 20
DESCRIPTION: Read three integer from user and find the middle number*/
#include<stdio.h>
int main()
{
    int num1, num2, num3;
    scanf("%d %d %d",&num1,&num2,&num3);
    if(num1>num2)
    
        if(num1<num3)
        
    printf("The middle number is %d",num1);
        
    
    else 
    
        if(num2>num3)
        
    printf("The middle number is %d",num2);
    
    else 
    
    printf("The middle number is %d",num3);
    
    
    
    else
    
        if(num2<num3)
        
    printf("The middle number is %d",num2);
        
        else
        
            if(num1>num3)
            
            printf("The middle number is %d",num1);
            
            else
            
                printf("The middle number is %d",num3);
            
        
    


return 0;
}
