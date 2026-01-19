import re
import cs50


def count_letters(text: str) -> int:
    total = 0
    for data in text:
        if data.isalnum():
            total += 1
    return total


def count_words(text: str) -> int:
    if len(text) == 0:
        return 0
    words = 1
    for data in text:
        if data.isspace():
            words += 1
    return words


def count_sentences(text: str) -> int:
    sentences = 0
    for data in text:
        if data == '.' or data == '!' or data == '?':
            sentences += 1
    return sentences


text = cs50.get_string("Text: ")

letters = count_letters(text)
words = count_words(text)
sentences = count_sentences(text)

L = (letters / words) * 100.00
S = (sentences / words) * 100.00

index = round((0.0588 * L) - (0.296 * S) - 15.80)

if index < 1:
    print("Before Grade 1")
elif index >= 16:
    print("Grade 16+")
else:
    print(f"Grade {index}")
