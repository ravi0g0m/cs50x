#include <cs50.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/*test cards card
4003600000000014
5555555555554444
378282246310005
*/

// prototypes
bool check_digits(long card_number, int expected_digits);

int get_card_digits(long card_number);

char *get_company(long card_number, int card_digits);

bool check_checksum(long card_number, int card_digits);

//////////////
int main(void)
{
    // get input from user
    // use get_long for input
    string card_type = "INVALID";
    long card_number = get_long("Number: ");
    int card_digits = get_card_digits(card_number);
    /* no longer used.
    if(check_digits(card_number, 13) == true)
    {
        card_digits = 13;
    }
    else if(check_digits(card_number, 15) == true)
    {
        card_digits = 15;
    }
    else if(check_digits(card_number, 16) == true)
    {
        card_digits = 16;
    }
    */

    // printf("card digits: %d\n",card_digits);
    //  process number only if the digits are 13, 15, 16
    if (card_digits == 13 || card_digits == 15 || card_digits == 16)
    {
        card_type = get_company(card_number, card_digits);
        // printf("card_type is: %s\n", card_type);
        //  check checksum only if a credit card belongs to a company
        if (strcmp(card_type, "INVALID") != 0)
        {
            // printf("strcmp is being executed\n");
            if (check_checksum(card_number, card_digits) == true)
            {
                // do nothing
            }
            else
            {
                card_type = "INVALID";
            }
        }
    }
    // print if creticard is valid.
    printf("%s\n", card_type);
}

// 1 no longer used.
//+++++++++++++++++++++++++++++++++++++++++++++++++++++
//  checks if a number has expected number of digits digits.
//  returns 1 if the number of digits in the card number matches number expected number of digits
//  else 0.

bool check_digits(long card_number, int expected_digits)
{
    long divisor = 1;
    for (int i = 0; i < expected_digits - 1; i++)
    {
        divisor = divisor * 10;
    }
    // To verify that a number if of n digits,
    // the number divided by a number with 1 followed by n-1 zeros should yeld a quotient of 1 or
    // more
    //   and less than 10

    int quotient = card_number / divisor;
    // printf("quotient: %d\n", quotient);
    if (quotient >= 1 && quotient < 10)
    {
        return true;
    }
    else
    {
        return false;
    }
}

// 2
//+++++++++++++++++++++++++++++++++++
//  wrote the this function because it simplifies the program compared to the above function.
//  Only works if the most significant digit of the credit number is not 0.
int get_card_digits(long card_number)
{
    long quotient = 1;
    int card_digits = 0;
    long divisor = 10;
    for (int i = 0; quotient > 0; i++)
    {
        // printf("divisor: %li\n",divisor);
        quotient = card_number / divisor;
        // printf("#quotient of %i-th loop is: %li\n", i, quotient);
        divisor = divisor * 10;
        card_digits = i + 1;
    }
    // printf("card_digits: %i\n", card_digits);
    return card_digits;
}

// 3
//+++++++++++++++++++++++++++++++++++++++++++++++++
char *get_company(long card_number, int card_digits)
{
    // check for number of digits
    // American Express 15 digits: AMEX\n
    // MasterCard 16 digits: MASTERCARD\n
    // Visa 13 or 16 digits: VISA\n
    // INVALID\n
    // check credit card company
    // American Express numbers start with 34 or 37.
    // MasterCard numbers start with 51, 52, 53, 54, or 55.
    // Visa numbers start with 4.
    // printf("f(get_company) > card_digits: %i\n", card_digits);
    if (card_digits == 13)
    {
        long divisor = pow(10, card_digits - 1);
        if (card_number / divisor == 4)
        {
            return "VISA";
        }
        else
        {
            return "INVALID";
        }
    }
    else if (card_digits == 15)
    {
        long divisor = pow(10, card_digits - 2);

        // printf("divisor : %li", divisor);

        int quotient = card_number / divisor;

        if (quotient == 34 || quotient == 37)
        {
            return "AMEX";
        }
        else
        {
            return "INVALID";
        }
    }
    else if (card_digits == 16)
    {
        long divisor = pow(10, card_digits - 1);
        /*
        for(int i = 0; i < card_digits; i++)
        {
            divisor = divisor * 10;
        }
        */
        // printf("divisor : %li\n", divisor);
        int quotient = card_number / divisor;
        // printf("quotient: %i\n", quotient);
        if (quotient == 4)
        {
            return "VISA";
        }
        else
        {
            divisor = divisor / 10;
            int q = card_number / divisor;
            if (q > 50 & q < 56)
            {
                return "MASTERCARD";
            }
            else
            {
                return "INVALID";
            }
        }
    }
    else
    {
        return "INVALID";
    }
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++
bool check_checksum(long card_number, int card_digits)
{
    int odd_sum = 0;
    int even_sum = 0;
    for (int i = 0; i < (card_digits / 2) + 1; i++)
    {
        // add the odd digit from the least signigicant side
        odd_sum = odd_sum + (card_number % 10);
        card_number = card_number / 10;

        // add the even digit
        int even_digit = card_number % 10;
        card_number = card_number / 10;
        even_digit = even_digit * 2; // as per Luhn's Algorithm
        if (even_digit > 9)
        {
            even_sum = even_sum + (even_digit % 10);
            even_digit = even_digit / 10;
            even_sum = even_sum + (even_digit % 10);
        }
        else
        {
            even_sum = even_sum + even_digit;
        }
    }
    // printf("sum of odd digits : %i\n", odd_sum);
    // printf("sum of even digits : %i\n", even_sum);
    if ((odd_sum + even_sum) % 10 == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// end of code
