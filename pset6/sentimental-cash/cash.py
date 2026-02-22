import cs50

COINS = {'quarter': 25,
         'dime': 10,
         'nickel': 5,
         'pennie': 1}


def main():

    while (True):
        change = cs50.get_float("Change: ")
        if change >= 0:
            break
        else:
            print("Please enter a number greater than or equal to zero")

    change = int(change * 100)
    coin_count = 0
    for coin in COINS:
        coin_value = COINS[coin]
        if change >= coin_value:
            coin_count += int(change / coin_value)
            change = change % coin_value

    print(coin_count)


main()
