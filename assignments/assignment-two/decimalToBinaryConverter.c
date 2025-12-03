#include<stdio.h>
#include<math.h>

int toBinary(int decimal){
    int count=0,rem=0;
    int binary=0;
    do{
        rem=decimal%2;
        decimal/=2;
        binary+=rem*pow(10,count);
        count++;
    }
    while(decimal!=0);
    return binary;
}

int main(){

    int num;
    printf("Enter a number to convert into binary: ");
    scanf("%d",&num);

    int binary = toBinary(num);
    printf("%d",binary);
}