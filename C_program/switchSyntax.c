#include<stdio.h>
int main(){
    int month, year;
    printf("Input month of the year (1-12): ");
    scanf("%d", &month);
    switch(month){
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            printf("31 days in a month\n");
            break;
        case 4: case 6: case 9: case 11:
            printf("30 days in a month\n");
            break;
        case 2:
            printf("Input year: ");
            scanf("%d", &year);
            if(year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)){
                printf("29 days in February (Leap Year)\n");
            } else {
                printf("28 days in February\n");
            }
            break;
        default:
            printf("Invalid month\n");
    }
    return 0;
}