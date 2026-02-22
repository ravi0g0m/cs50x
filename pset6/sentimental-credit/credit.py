import cs50

# AMEX: 15-digit
AMEX = {'total_digits': 15,
        'start_digits': [34, 37]
        }
# MASTERCARD: 16-digit
MASTERCARD = {'total_digits': 16,
              'start_digits': [51, 52, 53, 54, 55]
              }
# VISA: 13 and 16-digits
VISA = {
    'total_digits': [13, 16],
    'start_digits': 4
}


def main():
    card_number = cs50.get_string("Number: ")

    card_type = get_card_type(card_number)

    if card_type != "INVALID":
        if verify_card_checksum(card_number) != True:
            card_type = "INVALID"

    print(card_type)


def get_card_type(card_number):
    if isamex(card_number) == True:
        return "AMEX"
    elif isvisa(card_number) == True:
        return "VISA"
    elif ismastercard(card_number) == True:
        return "MASTERCARD"
    else:
        return "INVALID"


def isamex(card_number):
    if first_two_digits(card_number) in AMEX['start_digits'] and len(card_number) == AMEX['total_digits']:
        return True
    else:
        return False


def ismastercard(card_number):
    if first_two_digits(card_number) in MASTERCARD['start_digits'] and len(card_number) == MASTERCARD['total_digits']:
        return True
    else:
        return False


def isvisa(card_number):
    if int(card_number[0]) == VISA['start_digits'] and len(card_number) in VISA['total_digits']:
        return True
    else:
        return False


def first_two_digits(card_number):
    # print(((int(card_number[0])*10) + int (card_number[1])))
    return ((int(card_number[0])*10) + int(card_number[1]))


def verify_card_checksum(card_number):
    number = int(card_number)
    # print(number)
    sum = 0

    for i in range((len(card_number) // 2) + 1):
        temp = 0
        sum += number % 10
        number = number // 10
        # print(number)
        temp = 2 * (number % 10)
        number = number // 10
        # print(number)
        if temp > 9:
            sum += temp % 10
            temp = temp // 10
            sum += temp % 10
        else:
            sum += temp

    # print(sum)
    if sum % 10 == 0:
        return True
    else:
        return False


main()
