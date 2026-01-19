#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void caesarc_encode(string text, int key, char *ciphered_text);
char rotate(char text, int key);
int is_it_all_digits(string input);

int main(int args, char *argv[])
{
    if (args != 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }
    else if (!is_it_all_digits(argv[1]))
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }
    else if (atoi(argv[1]) < 0)
    {
        return 1;
    }

    string input_text = get_string("plaintext: ");
    int input_len = strlen(input_text);
    char *ciphered_text = calloc(input_len + 1, sizeof(char));
    if (ciphered_text == NULL)
    {
        return 1;
    }

    caesarc_encode(input_text, atoi(argv[1]), ciphered_text);

    printf("ciphertext: %s\n", ciphered_text);

    return 0;
}

int is_it_all_digits(string input)
{
    for (int i = 0; i < strlen(input); i++)
    {
        if (!isdigit(input[i]))
        {
            return 0;
        }
    }
    return 1;
}

char rotate(char text, int key)
{
    if (!isalpha(text))
    {
        return text;
    }

    if (islower(text))
    {
        int pos = text - 'a';
        pos = (pos + key) % 26;
        pos += 'a';
        return (char) pos;
    }
    else if (isupper(text))
    {
        int pos = text - 'A';
        pos = (pos + key) % 26;
        pos += 'A';
        return (char) pos;
    }

    return text;
}

void caesarc_encode(string text, int key, char *ciphered_text)
{
    int pos, current_pos;
    for (int i = 0; i < strlen(text); i++)
    {
        ciphered_text[i] = rotate(text[i], key);
    }
    ciphered_text[strlen(text)] = '\0';
}
