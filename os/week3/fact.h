#include "stdio.h"


int fact_recursive(int x){
    if(x == 0 || x == 1 ) return 1;
    return x*fact_recursive(x-1);
}

int fact_loop(int x){
    if(x ==0 || x ==1 )return 1;
    int retun = 1;
    for(int i =2;i<=x ;i++){
        retun = retun * i;
    }
    return retun;
}



