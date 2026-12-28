#include<stdio.h>
int main(){
    int age;
    int hasID;
    printf("Input your age: ");
    scanf("%d", &age);
    if(age>=18){
        printf("Do you have an ID? (1 for Yes, 0 for No): ");
        scanf("%d", &hasID);
        if(hasID==1){
            printf("You are allowed to vote.\n");
        } else {
            printf("You need an ID to vote.\n");
        }
    } else {
        printf("You are not allowed to vote.\n");
    }
   
    return 0;
}