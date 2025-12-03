#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct{
    int empID;
    char fullname[100];
    char designation[100];
    float salary;
}Employee;

void displayEmployees(Employee* eptr,int n){
    int i;
    printf("=====================================================================\n");
    printf("||%-10s||%-20s|| %-30s||%-20s||\n","ID","Name"," Designation","Salary");
    for(i=0;i<n;i++){
        printf("||%-10d||%-20s|| %-30s||%-20.3f||\n",eptr[i].empID,eptr[i].fullname,eptr[i].designation,eptr[i].salary);
    }
}

int findHighestSalary(Employee* eptr,int n){
    int i,max=0,maxIndex;

    for(i=0;i<n;i++){
        if(eptr[i].salary>max){
            max=eptr[i].salary;
            maxIndex=i;
        }
    }
    printf("The person with the Highest Salary is: \n");
    printf("||%-10s||%-20s|| %-30s||%-20s||\n","ID","Name"," Designation","Salary");
    printf("||%-10d||%-20s|| %-30s||%-20.3f||\n",eptr[maxIndex].empID,eptr[maxIndex].fullname,eptr[maxIndex].designation,eptr[maxIndex].salary);

    return maxIndex;
}

int searchEmployeesbyID(Employee* eptr, int empID,int n){
    int i;
    for(i=0;i<n;i++){
        if(eptr[i].empID==empID){
            printf("The person you're looking for is: \n");
            printf("||%-10s||%-20s|| %-30s||%-20s||\n","ID","Name"," Designation","Salary");
            printf("||%-10d||%-20s|| %-30s||%-20.3f||\n",eptr[i].empID,eptr[i].fullname,eptr[i].designation,eptr[i].salary);
            return i;
        }
    }  
    printf("\nNo person found.\n");
    return -1;
}

int searchEmployeesbyNAME(Employee* eptr,char Name[],int n){
    int i;
    for(i=0;i<n;i++){
        if(!(strcmp(eptr[i].fullname,Name))){
            printf("The person you're looking for is: \n");
            printf("||%-10s||%-20s|| %-30s||%-20s||\n","ID","Name"," Designation","Salary");
            printf("||%-10d||%-20s|| %-30s||%-20.3f||\n",eptr[i].empID,eptr[i].fullname,eptr[i].designation,eptr[i].salary);
            return i;
        }
    }  
    printf("\nNo person found.\n");
    return -1;
}

void addEmployeeData(Employee* emp,int n){

    if(emp==NULL){
        printf("Failed to allocate memory to ADD employees.\n\n");
        return;
    }
    int i;
    for(i=0;i<n;i++){
        printf("Enter the data of %dth Employee:\n",i+1);
        printf("Enter the Name: ");
        fgets(emp[i].fullname,sizeof(emp[i].fullname),stdin);
        emp[i].fullname[strcspn(emp[i].fullname,"\n")]='\0';
        printf("Enter the Designation: ");
        fgets(emp[i].designation,sizeof(emp[i].designation),stdin);
        emp[i].designation[strcspn(emp[i].designation,"\n")]='\0';
        // getchar();
        printf("Enter the ID: ");
        scanf("%d",&emp[i].empID);
        printf("Enter the Salary: ");
        scanf("%f",&emp[i].salary);
        getchar();

    }
}

int applyBonus(Employee* emp,int n){
    for(int i=0;i<n;i++){
        if(emp[i].salary<50000){
            printf("Bonus applied to Employee ID: %d, Name: %s",emp[i].empID,emp[i].fullname);
        }
    }
}

int main(){
    printf("\n==WELCOME TO THE EMPLOYEE DATA MANAGER==");
    int n,i,choice=-1,id;
    char name[100];
    Employee* emp;
    // Employee emp[] = {
    //     {101, "Ali Khan", "Software Engineer", 75000},
    //     {102, "Sara Ahmed", "Project Manager", 95000},
    //     {103, "Bilal Rafiq", "HR Specialist", 55000}
    // };

    while(choice!=0){
        printf("\nMENU\n1.Add Employees\n2.Display Employees\n3.Find Highest Salary.\n4.Search Employees by ID.\n5.Search Employees by NAME.\n7.Bonus Validity.\n0.Exit.\nEnter your choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                printf("\nEnter the number of employees you'd want to enter: \n");
                int n,i,choice=-1;
                scanf("%d",&n);
                emp = malloc(n*sizeof(Employee));
                getchar();
                addEmployeeData(emp,n);
                break;
            case 2:
                printf("Enter the number of Employees: ");
                scanf("%d",&n);
                displayEmployees(emp,n);
                break;
            case 3:
                printf("Enter the number of Employees: ");
                scanf("%d",&n);
                findHighestSalary(emp,n);
                break;
            case 4:
                printf("Enter the number of Employees: ");
                scanf("%d",&n);
                printf("Enter the ID you want to search: ");
                scanf("%d",&id);
                searchEmployeesbyID(emp,id,n);
                break;
            case 5:
                printf("Enter the number of Employees: ");
                scanf("%d",&n);
                printf("Enter the NAME you want to search: ");
                fgets(name,sizeof(name),stdin);
                name[strcspn(name,"\n")]='\0';
                searchEmployeesbyNAME(emp,name,n);
                break;
            case 6:
                printf("Enter the number of Employees: ");
                scanf("%d",&n);
                applyBonus(emp,n);
                break;
            case 0:
                printf("Exiting.\n");
                break;
            default:
                printf("Please enter a valid value.\n");
                break;
        }
    }
    return 0;
}
