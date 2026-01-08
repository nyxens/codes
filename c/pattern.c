#include <stdio.h>
void pattern(int n){
    printf("%d ", n);
    if(n<=0){
        return;
    }
    pattern(n - 5);
    printf("%d ", n);
}
int main(){
    int n;
    printf("Enter the input: ");
    scanf("%d",&n);
    pattern(n);
    return 0;
} 
