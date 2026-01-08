#include "factr.h"
#include "fact.h"
#include "square.h"
#include "evenodd.h"
#include "max.h"
#include "reverse.h"
int main(){
    int result;
    char a[] = "hello";
    result = factr(6);
    printf("%d \n", result);
    result = fact(6);
    printf("%d \n", result);
    result = square(6);
    printf("%d \n", result);
    result = evenodd(6);
    (result) ? printf("even\n") : printf("odd\n");
    result = max(6, 9);
    printf("%d \n", result);
    printf("%s\n", reverseString(a));
    return 0;
}