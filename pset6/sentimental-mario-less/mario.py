import cs50


def main():
    while (True):
        height = cs50.get_int("Height: ")
        if height > 0 and height <= 8:
            break
        else:
            print("please enter Height between 1 and 8 (inclusive)")

    for i in range(height):
        spaces = ' ' * (height - (i + 1))
        hashes = '#' * (i + 1)
        row = (spaces + hashes)
        print(row)


main()
