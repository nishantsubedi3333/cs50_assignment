import cs50


def check_luhn_algorithm(number: int) -> bool:
    i = 0
    mod = 0
    result = 0

    while (number > 0):
        mod = number % 10
        if i % 2 != 0:
            mod *= 2
            if mod > 9:
                mod = (mod % 10) + (mod // 10)
        result += mod
        i += 1
        number //= 10

    return (result % 10 == 0)


card_number = cs50.get_int("Number: ")
card_str = str(card_number)

input_length = len(card_str)

is_valid = 0

# Check for visa
if card_str.startswith('4'):
    if input_length == 13 or input_length == 16:
        is_valid = 1
# Check for mastercard
elif int(card_str[:2]) >= 51 and int(card_str[:2]) <= 55:
    if input_length == 16:
        is_valid = 1
# Check for amex
elif card_str.startswith('34') or card_str.startswith('37'):
    if input_length == 15:
        is_valid = 1

if not is_valid:
    print("INVALID")
    quit()

if check_luhn_algorithm(card_number):
    if card_str.startswith('4'):
        print("VISA")
    elif int(card_str[:2]) >= 51 and int(card_str[:2]) <= 55:
        print("MASTERCARD")
    elif card_str.startswith('34') or card_str.startswith('37'):
        print("AMEX")
    else:
        print("INVALID")
else:
    print("INVALID")
