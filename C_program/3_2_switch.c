#include<stdio.h>
int main(){
    int day;
    printf("Input today of the week (1-7): ");
    scanf("%d", &day);
    switch(day){
        case 1:
            printf("Monday\n");
            printf("8:00 AM - 11:00 AM: C Programming Class\n");
            printf("14:00 PM - 16:00 PM: Mathematics Class\n");
            break;
        case 2:
            printf("Tuesday\n");
            printf("Office Work\n");
            break;
        case 3:
            printf("Wednesday\n");
            printf("14:00 PM - 16:00 PM: C Programming Class\n");            break;
        case 4:
            printf("Thursday\n");
            printf("Office Work\n");
            break;
        case 5:
            printf("Friday\n");
            printf("Office Work\n");

            break;
        case 6:
            printf("Saturday\n");
            printf("7:00 AM - 9:00 AM: Mathematics Class\n");
            printf("10:00 AM - 12:00 PM: C Programming Class\n");
            break;
        case 7:
            printf("Sunday\n");
            printf("Holiday\n");
            break;
        default:
            printf("Invalid day\n");
    }
    return 0;
}