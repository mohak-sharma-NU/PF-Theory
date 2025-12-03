#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct{
    int id;
    int pScore;
    int lastAccess;
}Book;

int main(){
    int capacity,Q;
    printf("Enter:  Capacity No:Of operations\n");
    scanf("%d %d",&capacity,&Q);

    int i,j,size=0,timer=0;

    Book* shelf = malloc(capacity*sizeof(Book)); 

    char line[50];


    while(Q>0){
        char operation[15];
        int x, y=-1;
        fgets(line,sizeof(line),stdin);
        int result = sscanf(line,"%s %d %d",operation,&x,&y);
        timer++;

        if(result==3){
            int found = -1;
            for(i=0;i<size;i++){
                if(shelf[i].id==x){
                    found =i;
                    break;
                }
            }

            if(found!=-1){
                shelf[found].pScore = y;
                shelf[found].lastAccess = timer;
                continue;
            }

            if(size==capacity){
                int lastrmIndex = 0;
                for(int i = 1;i<size;i++){
                    if(shelf[i].lastAccess < shelf[lastrmIndex].lastAccess){
                        lastrmIndex = i;
                    }
                }
                shelf[lastrmIndex] = shelf[size - 1];
                size--;
            }
            shelf[size].id = x;
            shelf[size].pScore = y;
            shelf[size].lastAccess = timer;
            size++;
        }

        else if(result==2){
            int found = -1;

            for(int i=0;i<size;i++){
                if(shelf[i].id==x){
                    found = i;
                    break;
                }
            }

            if(found == -1){
                printf("-1\n");
            }else{
                shelf[found].lastAccess = timer;
                printf("%d\n",shelf[found].pScore);
            }
        }

        Q--;
    }

    return 0;
}