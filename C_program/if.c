#include<stdio.h>
int main(){
    int state;
    int choice;
    int thesis;
    printf("Enter your state score: ");
    scanf("%d",&state);
    if(state>=90){
        printf("Chosen to Work as Staff(1) or Employ(0): ");    
        scanf("%d",&choice);
        if(choice==1){
            printf("You are selected to work as Staff");
        }
        else {
            printf("You are Employed the company");
        }
    }else{
        if(state<90){
            printf("Input your thesis result: (1 for Pass, 0 for Fail): ");
            scanf("%d",&thesis);
            if(thesis==1){
                printf("you get certificate");
            }
            else{
                printf("You need one year more.");
            }
        }
    }
    
   
    return 0;
}