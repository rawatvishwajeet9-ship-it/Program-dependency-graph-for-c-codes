#include <stdio.h>
int main(){
    int balance;
    int withdraw;
    int remaining;
    printf("Enter balance: ");
    scanf("%d", &balance);
    printf("Enter withdraw amount: ");
    scanf("%d", &withdraw);
    remaining = balance - withdraw;
    if(remaining < 0) {
        printf("Insufficient Balance\n"); }
    if(remaining >= 0)  {
        printf("Transaction Successful\n");  }
    printf("Remaining = %d\n", remaining);
    return 0;}