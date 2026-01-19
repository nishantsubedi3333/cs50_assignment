#include <stdio.h>

int main()
{
    // Declaring variables
    int height, i, j, input_status;
    // Taking the height size from user
    printf("Height: ");
    input_status = scanf("%d", &height);

    // Rejecting anything other than integer
    if (!input_status)
    {
        return -1;
    }
    // reject any heights less than or equal to 0
    else if (height <= 0)
    {
        printf("not allowed\n");
        printf("Height: ");
        scanf("%d", &height);
    }

    // Generating the block
    for (i = height; i > 0; i--)
    {
        // printing the forward spaces
        for (j = 0; j < i - 1; j++)
        {
            printf(" ");
        }

        // printing the forward hashes
        for (j = height; j >= i; j--)
        {
            printf("#");
        }

        // printing the middle space
        printf("  ");

        // printing the backward hashes
        for (j = height; j >= i; j--)
        {
            printf("#");
        }

        // new line
        printf("\n");
    }

    return 0;
}
