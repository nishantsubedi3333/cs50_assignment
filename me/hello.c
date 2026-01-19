#include <stdio.h>

int main()
{
    // Declared variable to store name
    char name[50];
    // Asking the user for name
    printf("What's your name: ");
    // Taking the user's name
    scanf("%s", name);
    // printing hello username
    printf("hello, %s\n", name);
    return 0;
}
