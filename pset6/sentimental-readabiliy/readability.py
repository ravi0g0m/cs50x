import cs50


def main():
    # get input from the user
    text = cs50.get_string("Text: ")

    # count the number of letter
    letter_count = count_letters(text)

    # count the number of words
    word_count = count_words(text)

    # count the number of sentences
    sentence_count = count_sentences(text)

    # print(letter_count, word_count, sentence_count)

    # evaluate reading level ysing coleman-liau formaula
    result = apply_coleman_liau_formula(letter_count, word_count, sentence_count)

    # print the result
    print_result(result)


def count_letters(text):
    text = text.upper()
    count = 0
    for i in range(len(text)):
        if text[i] >= 'A' and text[i] <= 'Z':
            count += 1
    return count


def count_words(text):
    count = 0
    for i in range(len(text)):
        if text[i] == ' ':
            count += 1
    return count + 1


def count_sentences(text):
    count = 0
    for i in range(len(text)):
        if text[i] in ['.', '?', '!']:
            count += 1
    return count


def apply_coleman_liau_formula(letter_count, word_count, sentence_count):
    # average number of letter per hundred words
    L = (letter_count/word_count) * 100
    # average number of sentences per hundred words
    S = (sentence_count/word_count) * 100

    # print(L,S)
    # coleman-liau formula
    result = (0.0588 * L) - (0.296 * S) - 15.8
    # print(result)
    return result


def print_result(result):
    if result < 1:
        print("Before Grade 1")
    elif result > 16:
        print("Grade 16+")
    else:
        print(f"Grade {round(result)}")


main()
