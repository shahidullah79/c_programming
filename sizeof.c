#include<stdio.h>

int main(){
    printf("Size of int: %ld bytes\n", sizeof(int));
    printf("Size of char: %ld bytes\n", sizeof(char));
    printf("Size of float: %ld bytes\n", sizeof(float));
    printf("Size of double: %ld bytes\n", sizeof(double));
    printf("Size of long: %ld bytes\n", sizeof(long));
    printf("Size of long long: %ld bytes\n", sizeof(long long));
    printf("Size of long double: %ld bytes\n", sizeof(long double));
    printf("Size of short: %ld bytes\n", sizeof(short));
    printf("Size of unsigned int: %ld bytes\n", sizeof(unsigned int));
    printf("Size of unsigned char: %ld bytes\n", sizeof(unsigned char));
    printf("Size of string: %ld bytes\n", sizeof("Hello"));
    int a = 0, b = 1, c = 2, d = 3, e = 4;
    a = b - c + d * e;
    printf("%d", a);
    return 0;
}