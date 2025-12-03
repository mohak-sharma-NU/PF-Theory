#include<stdio.h>

float calculateRepayment(float loan,float interestRate,int years,float installment){
    if(loan<=0||years==0){
        return (loan<0)? installment+loan:0;
    }

    float extra,amount = loan*interestRate;

    loan+=amount;

    char A;
    printf("Were there any extra payments made this year(y/n)?");
    scanf(" %c",&A);
    if(A=='y'){
        printf("Enter the amount of extra payments: ");
        scanf("%f",&extra);
        loan-=extra;
    }

    loan-=installment;

    printf("\nYear : %d, Remaining loan: %f\n",years,loan);

    return installment + calculateRepayment(loan,interestRate,years-1,installment);
}

int main(){

    float loan=100000,interest=0.05,installment=35000;
    int years=3;

    float result = calculateRepayment(loan,interest,years,installment);

    printf("Total amount paid: %f",result);
    return 0;
}