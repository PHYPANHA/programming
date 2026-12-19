#include<stdio.h>
int main(){
    int x=5;
    printf("x&=3: %d\n", x&=3); // 1   
    printf("x|=3: %d\n", x|=3); // 7
    printf("x^=3: %d\n", x^=3); // 6
    printf("x<<=3: %d\n", x<<=3); // 40
    printf("x>>=3: %d\n", x>>=3); // 0
    return 0;
}