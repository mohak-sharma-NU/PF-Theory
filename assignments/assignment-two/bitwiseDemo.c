#include<stdio.h>

int main(){

    int a=0001,b=3;

    //
    a=(a<<2);
    a|=a;
    a=~a;
    printf("%d",a);



    return 0;
}