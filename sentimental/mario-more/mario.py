from cs50 import get_int

# get height between 1 and 8
while True:
    height = get_int("Height: ")
    if height > 0 and height < 9:
        break

# print piramids
for column in range(height):
    # print spaces first subtracting columns and 1
    for spaces in range(height - column - 1):
        print(f" ", end="")
    # print left blocks
    for left_block in range(column+1):
        print(f"#", end="")

    print("  ", end="")

    # print right blocks
    for right_block in range(column+1):
        print(f"#", end="")

    print()
