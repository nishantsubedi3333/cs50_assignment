#include <cs50.h>
#include <stdio.h>

// Get the length of the user input integer
int get_length_int(long int n)
{
    int i = 0;
    while (n > 0)
    {
        n /= 10;
        i++;
    }
    return i;
}

// Luhn Algorithm to check validity of a credit card
int check_luhn_algorithm(long int n)
{
    int mod = 0, result = 0, i = 0;

    while (n > 0)
    {
        mod = n % 10;
        if (i % 2 != 0)
        {
            mod *= 2;
            if (mod > 9)
            {
                mod = (mod % 10) + (mod / 10);
            }
        }
        result += mod;
        i++;
        n /= 10;
    }

    return (result % 10 == 0);
}

// Returns the first digit of an integer
int get_start_digit(long int n)
{
    while (n > 9)
    {
        n /= 10;
    }
    return n;
}

// Returns the first two digits of an integer
int get_start_two_digit(long int n)
{
    while (n > 99)
    {
        n /= 10;
    }
    return n;
}

int main()
{
    // Declaring variables
    long int ccnum;
    int input_length, card_brand, starts_with, starts_with_two, is_valid = 0;

    // Getting the card number from user
    ccnum = get_long("Number: ");

    // Card length
    input_length = get_length_int(ccnum);

    starts_with = get_start_digit(ccnum);
    starts_with_two = get_start_two_digit(ccnum);

    // Check for visa card
    if (starts_with == 4)
    {
        if (input_length == 13 || input_length == 16)
        {
            is_valid = 1;
        }
    }
    // Check for mastercard
    else if (starts_with_two >= 51 && starts_with_two <= 55)
    {
        if (input_length == 16)
        {
            is_valid = 1;
        }
    }
    // Check for amex
    else if (starts_with_two == 34 || starts_with_two == 37)
    {
        if (input_length == 15)
        {
            is_valid = 1;
        }
    }

    // Check if it is any of those 3 cards
    if (!is_valid)
    {
        printf("INVALID\n");
        return 0;
    }

    // Check for validity of the card using luhn algorithm
    if (check_luhn_algorithm(ccnum))
    {
        if (starts_with == 4)
        {
            printf("VISA\n");
        }
        else if (starts_with_two >= 51 && starts_with_two <= 55)
        {
            printf("MASTERCARD\n");
        }
        else if (starts_with_two == 34 || starts_with_two == 37)
        {
            printf("AMEX\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
    {
        printf("INVALID\n");
    }
    return 0;
}
