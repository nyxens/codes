#include <stdio.h>
int palindrome(int a[],int f,int l){
    if(f>=l)
        return 1;
    if(a[f]!=a[l])
        return 0;
    return palindrome(a,f+1,l-1);
}
int main(){
    int a[10];
    int x = 0;
    int n;
    printf("Enter the input: ");
    scanf("%d",&n);
    while(n>0){
        a[x++]=n%10;
        n/=10;
    }
    if(palindrome(a,0,x-1))
        printf("The number palindrome");
    else
        printf("The number is not palindrome");
    return 0;
} 