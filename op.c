#include <stdio.h>

int main()
{
    int a, b, c, d, e, f, result;

    a = 10;       
    b = 20;        

    c = a + b;     
    d = c * 2;      
    e = d - a;       
    f = e + b;       
    result = f * 3; 

    printf("Result = %d", result);

    return 0;
}