# imports can be anywhere, even in conditionals or functions but for inside some scope (say some function, they load only inside that scope)
from random import choice, randint, shuffle # import random could also work

# for from random import ... we can't do random.func
# for import random, we need random.choice -> which retains scope too thus allowing us to have a different choice function of ours too

coin = choice(["heads", "tails"]) # takes a list
print(coin)

number = randint(1, 10) # both endpoints included i.e. [1, 10]
print(number)

cards = ["jack", "queen", "king"]
shuffle(cards) # shuffles in place doesn't return
for card in cards:
    print(card)


import statistics

print(statistics.mean([100, 90])) # library also has statistics.geometric_mean(), statistics.harmonic_mean()

from sys import argv, exit

if len(argv) < 2:
    exit("Too few arguments")
elif len(argv) > 2:
    exit("Too many arguments")

# argv[1] separates from [0] and [2] by space although we can pass full name in quotes where all is taken at once -> Both double and single quotes work
print("Hello, my name is", argv[1]) # argv[0] is always the name (or path) of the script being executed.
# we could also use try catch as this causes IndexError if args not there (too few args case)

for arg in argv[1:]: # [a:b] slices list from index a to b with a inclusive b exclusive i.e. [a, b) and we can have [a:] to denote from a included to all and [:b] means all from front till before b
    print("hello, my name is", arg)
