#include<stdio.h>
#include<string.h>
#include<math.h>

int toBinary(int character){

    int count=0,rem=0;
    int binary=0;

    for(int i=0;i<9;i++){
        rem=character%2;
        character/=2;
        binary+=rem*pow(10,i);
    }
    return binary;
}

void encode(char msg[]){
    int len=strlen(msg);
    char reversedMsg[50];
    for(int i=0;msg[i]!='\0';i++){
        reversedMsg[i]=msg[len-i-1];
    }
    reversedMsg[len]='\0';
    printf("\nReversed String: %s",reversedMsg);
    char encodedString[50];
    for(int i=0;reversedMsg[i]!='\0';i++){
        int character = reversedMsg[i];
        character^=(1<<1);
        character^=(1<<4);
        encodedString[i]=character;
    }
    encodedString[len]='\0';
    printf("\nEncoded String: %s",encodedString);
}

void decode(char encodedmsg[]){
    int len=strlen(encodedmsg);
    char decodedmsg[50];
    for(int i=0;encodedmsg[i]!='\0';i++){
        char character=encodedmsg[i];
        character^=(1<<1);
        character^=(1<<4);
        decodedmsg[i]=character;
    }
    decodedmsg[len]='\0';
    printf("decoded: %s", decodedmsg);

    char corrected[50];
    for(int i=0;decodedmsg[i]!='\0';i++){
        corrected[i]=decodedmsg[len-1-i];
    }
    corrected[len]='\0';
    printf("\nDecoded String: %s",corrected);
}

int main(){


    int choice=0;
    char msg[50];
    do{
        printf("\n1.encode\n2.decode\n0.Exit\nEnter your choice: ");
        scanf("%d",&choice);
        getchar();
        switch(choice){
            case 1:
                printf("\nEnter your msg: ");
                fgets(msg,50,stdin);
                msg[strcspn(msg,"\n")]='\0';
                encode(msg);
                break;
            case 2:
                printf("\nEnter your msg: ");
                fgets(msg,50,stdin);
                msg[strcspn(msg,"\n")]='\0';
                decode(msg);
                break;
            case 0:
                printf("Exiting program.");
                break;
            default:
                printf("Please enter a valid value.");
                break;
        }
    }while(choice!=0);
    return 0;
}