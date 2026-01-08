#include "fact.h"
#include "square.h"
#include "evenodd.h"
#include "max.h"
#include "revers.h"

int main(){
    char a[] = "hemanths ";
    printf("fact using loop %d \n",fact_loop(5));
    printf("fact using recursive  %d \n",fact_recursive(5));
    printf("Square of number %d \n" ,square(5));
    printf("is Even ? %s \n" , isEven(5)  );
    printf("max between 5 n 4 is %d \n",max(4,5));
    printf("revers of hemanth %s",revers(a));
}