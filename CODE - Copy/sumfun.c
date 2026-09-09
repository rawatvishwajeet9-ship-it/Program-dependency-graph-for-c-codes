//sum function
#include <stdio.h>


int add(int a, int b);

int main(){
    int x;
    int y;
    int result;

    printf("Enter two numbers: ");
    scanf("%d%d", &x, &y);

    result = add(x, y);

    printf("Sum = %d\n", result);

    return 0;}


int add(int a, int b){
    int sum;

    sum = a + b;

    return sum;}