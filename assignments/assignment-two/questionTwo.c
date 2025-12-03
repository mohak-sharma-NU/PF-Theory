#include<stdio.h>
#include<string.h>


void askUserinfo(char *username,int *CNIC){
    printf("Enter your username: ");
    fgets(username,30,stdin);
    username[strcspn(username,"\n")]='\0';
    printf("Enter your CNIC.");
    scanf("%d",CNIC);
    // int cnic;
    // scanf("%d",&cnic);
    // *CNIC = cnic;
}

void displayInventory(int inventory[][3]){
    // int size = sizeof(inventory)/sizeof(inventory[0]);
    printf("Product Code\tQuantity\tPrice per Unit\n");
    for(int i=0;i<4;i++){
        for(int j=0;j<3;j++){
            printf("%d\t\t",inventory[i][j]);
        }
        printf("\n");
    }
}

void updateInventory(/*int quantityNeeded,int itemToAdd,int cart[],*/int inventory[][3]){
    // if(quantityNeeded>inventory[itemToAdd-1][1]){
    //     inventory[itemToAdd][1]-=quantityNeeded;
    //     cart[itemToAdd-1]=inventory[itemToAdd][2]*quantityNeeded;
    // }else{
    //     printf("Looks Like we ran out. Would you like to try again?");
    // }

    int choice=0,productToUpdate;
    do{
        printf("\nWhat do you want to update this time?:\n1.Quantity\n2.Product Price\n0.Exit");
        scanf("%d",&choice);
        printf("\nWhich product do you want to update? ");
        scanf("%d",&productToUpdate);
        switch(choice){
            case 1:
                printf("\nSet Quantity of Product %d,from %d to: ",inventory[productToUpdate-1][0],inventory[productToUpdate-1][1]);
                scanf("%d",&inventory[productToUpdate-1][1]);
                break;
            case 2:
                printf("\nSet Product code of Product %d,from %d to: ",inventory[productToUpdate-1][0],inventory[productToUpdate-1][2]);
                scanf("%d",&inventory[productToUpdate-1][2]);
                break;
            case 0:
                printf("\nGoing back to main menu.");
                break;
            default:
                printf("\nPlease enter a valid value.");
        }
    }while(choice!=0);
}

void addItemtoCart(int cart[],int prices[], int itemToAdd, int inventory[][3]){
    int quantityNeeded;
    printf("\nHow much of that item you need? ");
    scanf("%d",&quantityNeeded);
    if(quantityNeeded<inventory[itemToAdd-1][1]){
        inventory[itemToAdd-1][1]-=quantityNeeded;
        cart[itemToAdd-1]+=quantityNeeded;
        prices[itemToAdd-1]+=inventory[itemToAdd-1][2]*quantityNeeded;
        printf("\nItem successfully added to cart.");
    }else{
        printf("\nLooks Like we ran out. Would you like to try again?");
    }
}
void displayTotalBill(int cart[],int prices[]){
    int sum=0;
    char a;
    for(int i=0;i<4;i++){
        printf("\nYou bought %d of product 00%d, costing %d",cart[i],i+1,prices[i]);
        sum+=prices[i];
    }
    printf("Do you have a promo code for Eid2025?");
    scanf(" %c",&a);
    if(a=='y'||a=='Y'){
        float discount=sum*0.25;
        sum-=discount;
    }
    printf("Your total comes out to be: %d",sum);
}

void showInvoice(int cart[],int prices[]){
    int sum=0;
    char a;
    for(int i=0;i<4;i++){
        printf("You bought %d of product 00%d, costing %d",cart[i],i+1,prices[i]);
        sum+=prices[i];
    }
    printf("\nYour total (without discount) comes out to be: %d",sum);
    printf("\nDo you have a promo code for Eid2025?");
    scanf(" %c",&a);
    if(a=='y'||a=='Y'){
        float discount=sum*0.25;
        sum-=discount;
    }
    printf("\nYour total (with discount) comes out to be: %d",sum);
}

int main(){

    char username[30];
    int CNIC;

    //j=0 is product code,j=1 is Quantity and j=2 is preice per unit

    int inventory[4][3]={
        {1,50,100},
        {2,10,200},
        {3,20,300},
        {4,8,150}
    };

    int cart[4]={0},prices[4]={0};

    int choice=0;
    do{
        printf("\nWelcome the Inventory!\n1.Enter your Information.\n2.Display Inventory.\n3.Update Inventory.\n4.Add item to cart.\n5.Display total bill.\n6.Show Invoice. \n0.Exit\nEnter your choice:");
        scanf("%d",&choice);
        getchar();
        switch(choice){
            case 1:
                askUserinfo(username,&CNIC);
                break;
            case 2:
                displayInventory(inventory);
                break;
            case 3:
                updateInventory(inventory);
                break;
            case 4:
                int itemToAdd;
                printf("\nEnter the code of the item you want to enter: ");
                scanf("%d",&itemToAdd);
                addItemtoCart(cart,prices,itemToAdd,inventory);
                break;
            case 5:
                displayTotalBill(cart,prices);
                break;
            case 6:
                showInvoice(cart,prices);
                break;
            case 0:
                printf("\nExiting system.");
                break;
        }
    }while(choice!=0);
    // char username[30];
    // int CNIC;



    // askUserinfo(username,&CNIC);

    // printf("\nUsename: %s",username);
    // printf("\nCNIC: %d",CNIC);
    return 0;
}