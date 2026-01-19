#include <ctype.h>
#include <stdio.h>
#include <string.h>
#define MAX 50

// Different points for different alphabets
int get_point(char letter)
{
    switch (letter)
    {
        case 'b':
        case 'c':
        case 'm':
        case 'p':
            return 3;
        case 'd':
        case 'g':
            return 2;
        case 'f':
        case 'h':
        case 'v':
        case 'w':
        case 'y':
            return 4;
        case 'j':
        case 'x':
            return 8;
        case 'k':
            return 5;
        case 'q':
        case 'z':
            return 10;
        case 'a':
        case 'e':
        case 'i':
        case 'l':
        case 'n':
        case 'o':
        case 'r':
        case 's':
        case 't':
        case 'u':
            return 1;
        default:
            return 0;
    }
}

// Computes the total score for player entered word
int compute_score(const char *word)
{
    int total_point = 0, point = 0;

    for (int i = 0; i < strlen(word); i++)
    {
        // Checks if the input is alphabet or not
        if (isalpha(word[i]))
        {
            // Converts the alphabet letter into lower case and calls the function get_point to get
            // point
            point = get_point(tolower(word[i]));
            total_point += point;
        }
    }

    return total_point;
}

int main()
{
    // Declaring variables
    int total_points_player_one = 0, total_points_player_two = 0;
    char player_one_input[MAX], player_two_input[MAX];

    // Requesting for input form the players
    printf("Player 1: ");
    scanf("%s", player_one_input);
    printf("Player 2: ");
    scanf("%s", player_two_input);

    // Getting the players score
    total_points_player_one = compute_score(player_one_input);
    total_points_player_two = compute_score(player_two_input);

    // Comparing the scores and displaying the result
    if (total_points_player_one > total_points_player_two)
    {
        printf("Player 1 Wins\n");
    }
    else if (total_points_player_one < total_points_player_two)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }

    return 0;
}
