#include<stdio.h>
int main(){
    int idpoor;
    char grade;
    printf("If you have IDPoor input 1, if you don't have IDPoor input 0: ");
    scanf("%d", &idpoor);
    printf("Input your grade: ");
    scanf(" %c", &grade);
    if (idpoor == 0){
        if (grade == 'A'){
            printf("You get 100%% Scholarship\n");
        } else if (grade == 'B'){
            printf("You get 75%% Scholarship\n");
        } else if (grade == 'C'){
            printf("You get 50%% Scholarship\n");
        } else if (grade == 'D'){
            printf("You get 25%% Scholarship\n");
        } else if (grade == 'E'){
            printf("You get 10%% Scholarship\n");
        } else {
            printf("You don't get any Scholarship\n");
        }
    } else {
        printf("You get 100%% Scholarship by IDPoor\n");
    }
}