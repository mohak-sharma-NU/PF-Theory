#include<stdio.h>
#include<string.h>

void addNewBook(int isbn[],int quantities[],float prices[],char titles[][50]){
    int i=0;
    printf("Enter the index of book(i): ");
    scanf(" %d",&i);
    printf("Enter the ISBN number of the Book: ");
    scanf(" %d",&isbn[i]);
    printf("Enter the quantity of the Book: ");
    scanf(" %d",&quantities[i]);
    printf("Enter the price of the Book: ");
    scanf(" %f",&prices[i]);
    printf("Enter the title of the Book: ");
    char title[50];

    getchar();
    fgets(title,sizeof(title),stdin);
    title[strcspn(title, "\n")] = '\0';

    for(int j=0;j<sizeof(title)/sizeof(title[0]);j++){
        titles[i][j] = title[j];
    }
}

void printBookTitle(char title[]){
    for(int j=0;title[j]!='\0';j++){
    if((title[j]>=65||title[j]<=90)||(title[j]>=97||title[j]<=122))
        printf("%c",title[j]);
    }
}
void processSale(int isbn[],int quantities[],float prices[],char titles[][50]){
    int isbntobuy,noOfcopies,choice=0;
    do{
        do{
            printf("Enter the isbn of the book you want to buy (11 digits no): ");
            scanf("%d",&isbntobuy);
            printf("Enter the number of copies you want to buy (>0): ");
            scanf("%d",&noOfcopies);
        }while(noOfcopies<=0);

        for(int i=0;i<100;i++){
            if(isbntobuy==isbn[i]){
                printf("Book found at index %d",i);
                if(quantities!=0){
                    if(quantities[i] - noOfcopies>=0){
                        quantities[i]-=noOfcopies;
                        int index=i;
                        printf("Sale Processed.\n%d copies of book:\n ",noOfcopies);
                            printBookTitle(titles[i]);
                            // for(int j=0;titles[i][j]!='\0';j++){
                            //     if((titles[i][j]>=65||titles[i][j]<=90)||(titles[i][j]>=97||titles[i][j]<=122))
                            //         printf("%c",titles[i][j]);
                            // }
                        printf("\nFor %d each.",prices[index]);
                    }else{
                        printf("You want to buy more books than we have in stock. Please update your quantity.");
                    }
                }else{
                    printf("That book is out of stock. would you like to but another.");
                }
            }
        }
        printf("Do you want to buys more books? (enter 0 to exit.)");
        scanf("%d",&choice);
    }while(choice!=0);
}

void generateLowStockReport(int isbn[],int quantities[],float prices[],char titles[][50]){
    for(int i=0;(titles[i][0]>=65&&titles[i][0]<=90)||(titles[i][0]>=97&&titles[i][0]<=122);i++){
        if(quantities[i]<5&&quantities[i]>-1){
            printBookTitle(titles[i]);
            // printf("The Book:\n ");
            // for(int j=0;titles[i][j]!='\0';j++){
            //     if((titles[i][j]>=65&&titles[i][j]<=90)||(titles[i][j]>=97&&titles[i][j]<=122))
            //         printf("%c",titles[i][j]);
            // }
            printf("\nis short. (less than five are available.)\n");
        }
    }
}

void getBookDetails(int i,int isbns[],int quantities[],float prices[],char titles[][50]){
    printf("Book Title: ");
    printBookTitle(titles[i]);
    // for(int j=0;titles[i][j]!='\0';j++){
    //     if((titles[i][j]>=65&&titles[i][j]<=90)||(titles[i][j]>=97&&titles[i][j]<=122))
    //         printf("%c",titles[i][j]);
    // }
    printf("\nISBN: %d",isbns[i]);
    printf("\nQuantity: %d",quantities[i]);
    printf("\nPrice: %f",prices[i]);
}
int main(){
    // int isbns[100]={0},quantities[100]={0};
    // float prices[100]={0.00};
    // char titles[100][50];

    // int isbns[100] = {9780131101630, 9780596009205, 9780262033848, 9780132350884, 9781491950296};
    int isbns[100] = {131101630, 596009205, 262033848, 132350884, 491950296};
    int quantities[100] = {4, 5, 8, 3, 6};
    float prices[100] = {45.50, 39.99, 55.75, 42.00, 60.25};
    char titles[100][50] = {
    "The C Programming Language",
    "Head First C",
    "Introduction to Algorithms",
    "Clean Code",
    "Python for Data Analysis"
    };

    int choice=0;

    do{
        printf("\n\n1.Add New Book\n2.Process Sale\n3.Generate Stock Report.\n4.Get book details.\n0.Exit\nEnter your Choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                addNewBook(isbns,quantities,prices,titles);
                break;
            case 2:
                processSale(isbns,quantities,prices,titles);
                break;
            case 3:
                generateLowStockReport(isbns,quantities,prices,titles);
                break;
            case 4:
                int i=0;
                do{
                    printf("Enter the index of the book you want to know about(0-99): ");
                    scanf("%d",&i);
                    getBookDetails(i,isbns,quantities,prices,titles);
                }while(i<0||i>99);
                break;
            case 0:
                printf("\nExiting Application\n");
                break;
        }
    }while(choice!=0);

    return 0; 
}
