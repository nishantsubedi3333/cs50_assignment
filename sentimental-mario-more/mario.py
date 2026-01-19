height = input("Height: ")
isNum = height.replace('-', '')

if not isNum.isdigit():
    print("Not Allowed")

    height = int(input("Height: "))

    if height <= 0 or height > 8:
        print("Not Allowed")
        quit()

    quit()

height = int(height)

if height <= 0 or height > 8:

    print("Not Allowed")

    height = int(input("Height: "))

    if height <= 0 or height > 8:
        print("Not Allowed")
        quit()

for i in range(height-1, -1, -1):

    for j in range(0, i):
        print(" ", end="")

    for j in range(height, i, -1):
        print("#", end="")

    print("  ", end="")

    for j in range(height, i, -1):
        print("#", end="")

    print()
