answer = input("What is your name? ")
"""
print("What is yout name?")
answer = input()
"""

# remove whitespaces from string
answer = answer.strip()
# Not from middle just left and right, we also have lstrip and rstrip

# capitalize user's name
answer = answer.title() # All words first letter
# answer = answer.capitalize() -> Only first letter

# Chain function -> name = name.strip().title()
# name = input("What's your name? ").strip().title()

# print(*objects, sep=' ', end='\n', file=sys.stdout, flush=False) -> Named parameters (not necessarily in order)
# python can have '' or "" doesn't matter
# print("hello, \"friend\"") same as print('hello, "friend"')
print("hello, " + answer)
# print("hello,", answer)
# print(f"hello, {answer}")


x = int(input("What is x? "))
y = int(input("What is y? "))

print(x + y)

a = float(input("What is x? "))
b = float(input("What is y? "))

print(a + b)
print(f"{round(a + b) : ,}") # works as python by default groups by 3 -> we can't change default grouping from 3 to 2 or 4 we need custom function
# Same as print(format(round(a + b), ",")

# round(number [, ndigits]) -> [] means optional
print(round(x / y, 2))
# OR we could do: print(f"{z : .2f}")

# flush stream -> sys.stdout.flush()

# NOTE: python allows nested functions

def main():
    name = input("NAME: ")
    hello(name)

def hello(to = "world"):
    print(f"hello, {to}")

def square(x):
    return x * x
    
main()
