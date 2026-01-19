#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_it_valid(string text);
void encode_string(string text, string key, char ciphered_text[]);

int main(int args, char *argv[])
{
    if (args != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (is_it_valid(argv[1]) != 0)
    {
        if (strlen(argv[1]) != 26)
        {
            printf("Key must contain 26 characters.\n");
        }
        else
        {
            printf("Key must contain 26 unique alphabetic characters.\n");
        }
        return 1;
    }

    string user_input = get_string("plaintext: ");

    int input_len = strlen(user_input);
    char *ciphered_text = calloc(input_len + 1, sizeof(char));
    if (ciphered_text == NULL)
    {
        return 1;
    }

    encode_string(user_input, argv[1], ciphered_text);

    printf("ciphertext: %s\n", ciphered_text);
    free(ciphered_text);

    return 0;
}

int is_it_valid(string text)
{
    if (strlen(text) != 26)
    {
        return 1;
    }

    int counts[26] = {0};

    for (int i = 0; i < 26; i++)
    {
        char c = text[i];

        if (!isalpha(c))
        {
            return 1;
        }

        int index = toupper(c) - 'A';

        counts[index]++;
        if (counts[index] > 1)
        {
            return 1;
        }
    }
    return 0;
}

void encode_string(string text, string key, char ciphered_text[])
{
    int index;
    for (int i = 0; i < strlen(text); i++)
    {
        if (isalpha(text[i]))
        {
            if (islower(text[i]))
            {
                index = text[i] - 'a';
                ciphered_text[i] = tolower(key[index]);
            }
            else
            {
                index = text[i] - 'A';
                ciphered_text[i] = toupper(key[index]);
            }
        }
        else
        {
            ciphered_text[i] = text[i];
        }
    }
    ciphered_text[strlen(text)] = '\0';
}
