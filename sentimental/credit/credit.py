from cs50 import get_int

# get card number
card_number = get_int("Number: ")

first_step = card_number
check_sum = 0
divider = 10

card_len = len(str(card_number))

# check type of card
is_visa = False
is_amex = False
is_master = False

first_range = 0
second_range = 0

if card_len == 16: # ------------------VISA or MASTER length check
    first_range = 8
    second_range = 8

    is_visa = True
    is_master = True
elif card_len == 13: # ------------------VISA length check
    first_range = 6
    second_range = 6

    is_visa = True
elif card_len == 15: # ------------------AMEX length check
    first_range = 7
    second_range = 8

    is_amex = True
else:
    print("INVALID")


# divide by 10 and again get the remain of 10 with % -> until finished
for _ in range(first_range):
    check_number = (first_step // divider) % 10

    if (check_number * 2) >= 10:
        check_sum = check_sum + (check_number * 2 // 10) + (check_number * 2 % 10)
    else:
        check_sum = check_sum + check_number * 2

    divider = divider * 100

# reset divider
divider = 1

# handle odd digits card
if card_len == 13:
    check_sum = check_sum + (card_number // 1000000000000)

# divide original number and get the remain with % then divide by 10 -> until finished
for _ in range(second_range):
    check_sum = check_sum + (first_step // divider) % 10;

    divider = divider * 100

# divide checkSum by 10 with % and if remain is 0 set to 'valid'
is_valid = False

if check_sum % 10 == 0:
    is_valid = True
else:
    print("INVALID")

# final check, see which card is it
if (is_valid and is_amex and card_number // 10000000000000 == 37) or (is_valid and is_amex and card_number // 10000000000000 == 34):
    print("AMEX")
elif is_valid and is_master and (card_number // 100000000000000 == 51 or card_number // 100000000000000 == 52 or card_number // 100000000000000 == 53 or card_number // 100000000000000 == 54 or card_number // 100000000000000 == 55):
    print("MASTERCARD")
elif is_valid and is_visa and (card_number // 1000000000000000 == 4 or card_number  // 1000000000000 == 4):
    print("VISA")
else:
    print("INVALID")
