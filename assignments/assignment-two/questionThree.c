#include<stdio.h>

void updateSectorstatus(int statuses[][3]){

    int i,j,input;

    printf("\nFor sector to be updated, enter the row and column number:between 0-2");
    printf("\nEnter row: ");
    scanf("%d",&i);
    while(i<0||i>2){
        printf("\nPlease enter a valid Row number (0-2)");
        scanf("%d",&i);
    }
    printf("\nEnter column: ");
    scanf("%d",&j);
    while(j<0||j>2){
        printf("\nPlease enter a valid Column number (0-2)");
        scanf("%d",&j);
    } 

    printf("\nEnter power status:[1=ON, 0=OFF]:  ");
    scanf("%d",input);
    if(input==1)
        statuses[i][j]|=(1<<0);
    else if(input==0){
        statuses[i][j]&=~(1<<0);
    }
    printf("\nEnter overload status:[1=OVERLOADED, 0=NORMAL]:  ");
    scanf("%d",input);
    if(input==1)
        statuses[i][j]|=(1<<1);
    else if(input==0){
        statuses[i][j]&=~(1<<1);
    }
    printf("\nEnter Maintainence status:[1=Required, 0=Not required]:  ");
    scanf("%d",input);
    if(input==1)
        statuses[i][j]|=(1<<2);
    else if(input==0){
        statuses[i][j]&=~(1<<2);
    }
    statuses[i][j]&=7;
}

void querySectorstatus(int statuses[][3]){
    int i,j;
    printf("\nTo query a sector, enter the row and column number:between 0-2");
 
    printf("\nEnter row: ");
    getchar();
    scanf("%d",&i);
    while(i<0||i>2){
        printf("\nPlease enter a valid Row number (0-2)");
        scanf("%d",&i);
    }
    printf("\nEnter column: ");
    getchar();
    scanf("%d",&j);
    while(j<0||j>2){
        printf("\nPlease enter a valid Column number (0-2)");
        scanf("%d",&j);
    } 
    
    int status = statuses[i][j];
    if((status>>0)&1==1){
        printf("Power ON ");
    }else if((status>>0)&1==0){
        printf("Power OFF ");
    }
    printf("|");
    if((status>>1)&1==1){
        printf(" Sector Overloaded ");
    }else if((status>>1)&1==0){
        printf(" Sector Under Normal Load ");
    }
    printf("|");
    if((status>>2)&1==1){
        printf(" Maintainance Needed. ");
    }else if((status>>2)&1==0){
        printf(" Maintainence not Required. ");
    }
}
void runSystemdiagnostic(int statuses[][3]){
    int i,j;
    for(i=0;i<3;i++){
        for(j=0;j<3;j++){
            int status = statuses[i][j];
            if((status>>1)&1==1){
                printf("\nSector [%d][%d] is Overloaded.\n",i,j);
            }
            if((status>>2)&1==1){
                printf("\nSector [%d][%d] Needs Maintainence.\n",i,j);
            }
        }
    }
}

int main(){

    int statuses[3][3]={
        {0,7,3},
        {2,0,4},
        {5,2,0}
    };

    // int statuses[3][3]={0};

    int choice=0;

    do{
        printf("\nWhat do you want to do? \n1.Update Sector Status.\n2.Query Sector Status.\n3.Run System Diagnostic\nEnter your Choice: ");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                updateSectorstatus(statuses);
                break;
            case 2:
                querySectorstatus(statuses);
                break;
            case 3:
                runSystemdiagnostic(statuses);
                break;
            case 0:
                printf("Exiting System.");
                break;
            default:
                printf("Please enter a valid value.");
                break;
        }
    }while(choice!=0);
    return 0;
}