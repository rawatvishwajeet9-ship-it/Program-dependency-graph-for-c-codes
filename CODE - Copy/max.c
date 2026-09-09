#include <stdio.h>

int multiply(int a, int b){
    int result;

    result = a * b;

    return result;}

int findMax(int x, int y){
    if(x > y)   {
        return x;  }

    return y;}

int main(){
    int a;
    int b;
    int product;
    int max;

    printf("Enter two numbers: ");
    scanf("%d%d", &a, &b);

    product = multiply(a, b);

    max = findMax(product, a);

    if(max > 100) {
        printf("Large Value\n");   }

    if(max <= 100)  {
        printf("Small Value\n");  }

    printf("Max = %d\n", max);

    return 0;}