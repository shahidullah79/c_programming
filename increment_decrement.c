#include<stdio.h>

int main(){
    int a = 10, b = 100;
    float c = 10.5, d = 100.5;


    printf("Value of a is %d\n", a);
    printf("Value of b is %d\n", b);
    printf("Value of c is %f\n", c);
    printf("Value of d is %f\n", d);

    printf("Value of ++a is %d\n", ++a);
    printf("Value of --b is %d\n", --b);
    printf("Value of ++c is %f\n", ++c);
    printf("Value of --d is %f\n", --d);



    printf("Value of a++ is %d\n", a++);
    printf("Value of b-- is %d\n", b--);
    printf("Value of c++ is %f\n", c++);
    printf("Value of d-- is %f\n", d--);


    printf("Value of a is %d\n", a);
    printf("Value of b is %d\n", b);
    printf("Value of c is %f\n", c);
    printf("Value of d is %f\n", d);
    return 0;
}