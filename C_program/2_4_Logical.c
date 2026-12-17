#include<stdio.h>
int main(){
    int x = 5;
    int y = 3;
    printf("Logical AND (&&): %d\n", x && y); // Logical AND = 1 (true)
    printf("Logical OR (||): %d\n", x || y);  // Logical OR = 1 (true)
    printf("Logical NOT (!): %d\n", !x);       // Logical NOT = 0 (false)
    return 0;
}