#include<stdio.h>
int main(){
    int a  = 5;
    int b  = 5;
    int c  = 5;
    int d  = 5;
    int e  = 5;
    int f  = 5;
    printf("a += 3: %d\n", a += 3); // 8
    printf("a -= 3: %d\n", a -= 3); // 5
    printf("a *= 3: %d\n", a *= 3); // 15
    printf("a /= 3: %d\n", a /= 3); // 5
    printf("a %= 3: %d\n", a %= 3); // 2
    printf("b &= 3: %d\n", b &= 3); // 1
    printf("c |= 3: %d\n", c |= 3); // 7
    printf("d ^= 3: %d\n", d ^= 3); // 6
    printf("e <<= 3: %d\n", e <<= 3); // 40
    printf("f >>= 3: %d\n", f >>= 3); // 0
    return 0;
}