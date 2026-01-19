#include <stdio.h>

// Function that returns the total coins needed for change
int get_change_for(int amount)
{
    if (amount == 0)
    {
        return 0;
    }
    // Declaring variable
    int twentyfive, ten, five, one;

    // Handles 25 cents coins
    twentyfive = amount / 25;
    amount -= (twentyfive * 25);

    // Handles ten cents coins
    ten = amount / 10;
    amount -= (ten * 10);

    // Handles 5 cents coins
    five = amount / 5;
    amount -= (five * 5);

    // Handles one cent coins
    one = amount;

    // Returns total coins needed
    return (one + five + ten + twentyfive);
}

int main()
{
    // Declaring variables
    int total, amount, input_status;

retry:
    // Asking user for change owned
    printf("Change owed: ");
    input_status = scanf("%d", &amount);

    // Retry if the amount entered is -1
    if (amount == -1 || input_status != 1)
    {
        goto retry;
    }

    // Calling the get_change_for function and storing the returned value
    total = get_change_for(amount);

    // Showing the total coins needed
    printf("%d", total);

    return 0;
}
