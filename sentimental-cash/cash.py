import cs50

# Calculates the total amount of
# pennies, nickels, dimes and quarters needed for change
def get_change_for(amount: float):

    if amount == 0:
        return 0

    amount = int(amount * 100)

    quarters = int(amount / 25)
    amount -= (quarters * 25)

    dimes = int(amount / 10)
    amount -= (dimes * 10)

    nickels = int(amount / 5)
    amount -= (nickels * 5)

    pennies = int(amount)

    return (quarters + dimes + nickels + pennies)


amount = cs50.get_float("Enter amount: ")

while (amount < 0):
    amount = cs50.get_float("Enter amount: ")

print(get_change_for(amount))
