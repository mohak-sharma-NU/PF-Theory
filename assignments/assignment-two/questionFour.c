#include<stdio.h>
#define MAX 5
//Using global variables as we'll need them for defined functions
int stack[MAX];
int top = -1;
void push(int toInsert){
    top++;
    if(top<5&&top>-1){
        stack[top]=toInsert;
    }else if(top>4){
        printf("Stack is full. Pop an element to make space.");
    }else{
        printf("Enter a valid Number.");
    }
}

void pop(){
    if(top>-1){
        stack[top]=0;
        top--;
    }else{
        printf("Stack is empty. Nothing to remove.");
    }
}

void peek(){
    printf("%d",stack[top]);
}

void display(){
    for(int i=0;i<5;i++){
        printf("%d\n",stack[i]);
    }
}
int main(){

    // printf("Enter the the size of the stack.");
    // scanf("%d",&n);
    // int stack[50]={0};
    // int size = sizeof(stack)/sizeof(stack[0]);
    int choice=0,n=0;
    
    do{
        printf("\n1.Add new Element (push)\n2.Remove latest element (pop)\n3.Show latest element (Peek)\n4.Display All Elements (display).\n0.Exit. \nEnter your choice.");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                printf("Enter the element you want to push: ");\
                scanf("%d",&n);
                push(n);
                break;
            case 2:
                pop();
                break;
            case 3:
                peek();
                break;
            case 4:
                display();
                break;
            case 0:
                printf("Exiting Program.");
                break;
            default:
                printf("Please enter a valid value.(0-4)");
                break;
        }
    }while(choice!=0);

    return 0;
}