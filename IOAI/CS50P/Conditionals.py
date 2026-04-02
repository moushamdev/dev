x = int(input("What is x? "))
y = int(input("What is y? "))

# Python allows the integer to grow as they are stored as array of each digit and thus no overflow unless no more memory

# Indentation is essential in python
if x < y:
    print("x is less than y")
elif x > y:
    print("x is greater than y")
else:
    print("x is equal to y")
    
if x < y or x > y: # same as x != y
    print("x is not equal to y")
else:
    print("x is equal to y")

if 3 < x <= 5: # NOTE SYNTAX
    print("GOOD")

# pythonic -> Generally what is doen in python (Often synatx not there in other languages)
def is_even(n):
    return True if n % 2 == 0 else False # SAME AS: return n % 2 == 0
# NOTE anything after return is never executed

"""
SAME AS:
    
def is_even(n):
    if (n % 2):
        return True
    else:
        return False
"""

name = input("What's your name? ")

# match in python same as switch in c++ or other languages

match name:
    case "Harry" | "Hermoine" | "Ron":
        print("Gryffindor")
    case "Draco":
        print("Slytherin")
    case _: # default
        print("Who?")
