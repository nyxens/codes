#include <stdio.h>
int sum(int x){
    if(x==0)
        return 0;
    return (x%10)+sum(x/10);
}
int main(){
    int input;
    printf("Enter the input: ");
    scanf("%d",&input);
    printf("Sum of digits of %d is %d",input,sum(input));
    return 0;
} 