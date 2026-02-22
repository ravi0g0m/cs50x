#include <cs50.h>
#include <stdio.h>

// Program to calculate the least number of coins for the change owed.
// Avalable coins 25, 10, 5 and 1 cent coins. As many as required.
// Exact change has to be returned to the customer.

//////////////
int main(void)
{
    const int quarter = 25;
    const int dime = 10;
    const int nickel = 5;
    const int penny = 1;
    // get change owed from the user.
    // The user is expected to input interms of cents
    int change_owed = get_int("Change Owed :");
    // force the user to enter a positive integer
    while (change_owed < 0)
    {
        printf("Only a positive integer or zero is allowed as input.\n");
        change_owed = get_int("Change Owed :");
    }

    // calculate the least number of coins
    int coins = 0;
    if (change_owed >= quarter)
    {
        coins = change_owed / quarter;
        change_owed = change_owed % quarter;
    }
    if (change_owed >= dime)
    {
        coins = coins + (change_owed / dime);
        change_owed = change_owed % dime;
    }
    if (change_owed >= nickel)
    {
        coins = coins + (change_owed / nickel);
        change_owed = change_owed % nickel;
    }
    if (change_owed >= penny)
    {
        coins = coins + (change_owed / penny);
    }
    // print the answer.
    printf("%i\n", coins);
}
