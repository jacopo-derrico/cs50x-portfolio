from cs50 import get_string

text = get_string("Text: ")

letters = 0
words = 1
sentences = 0

# text length
text_len = len(text)

# loop inside text to define words and sentences
for i in range(text_len):
    if text[i].isalpha():
        letters += 1
    elif text[i].isspace():
        words += 1
    elif text[i] == '.' or text[i] == '!' or text[i] == '?':
        sentences += 1

# L average n letters per 100 words
L_avg = letters / words * 100
# S average sentences per 100 words
S_avg = sentences / words * 100

index = 0.0588 * L_avg - 0.296 * S_avg - 15.8
index = round(index)

# print result
if index < 1:
    print("Before Grade 1")
elif index >= 16:
    print("Grade 16+")
else:
    print(f"Grade {index}")
