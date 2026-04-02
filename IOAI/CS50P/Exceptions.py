# print("hello, world) -> Quote not closed gives, SyntaxError: unterminated string literal

x = int(input("What's x? ")) # if the input is say cat -> ValueError: invalid literal for int() with base 10: 'cat'
print(f"x is {x}")
# HANDLING ValueError
try:
    a = int(input("What's a? "))
    print(f"a is {a}")
except ValueError:
    print("a is not an integer")
"""
# CATCH ABSOLUTELY EVERYTHING (INCLUDING KeyboardInterrupt, SystemExit) -> Bad Practice
except:
    ...

# CATCH ALMOST ALL NORMAL ERRORS AS Exception IS THE BASE CLASS FOR ALMOST ALL RUNTIME ERRORS
except Exception:
    ...

except Exception as e:
    print("Error: ", e)
    
"""

# Python doesn't have block scope, scope created only in module (file itself), class and def (functions)

try:
    b = int(input("What's x? "))
except ValueError:
    print("x isn't an integer")
else:
    print(f"b is {b}") # print outside the else block normally may cause NameError as the variable may never even be created 
    
while True:
    try:
        c = int(input("What's x? "))
    except ValueError:
        print("c is not an integer")
    else:
        break
    
print(f"c is {c}")

"""
We could also do

while True:
    try:
        x = int(input("What's x? "))
        break
    except ValueError:
        print("x is not an integer")
        
print(f"x is {x}")


For function we could

def get_int():
    while True:
        try:
            return int(input("What's x? ))
        except ValueError:
            print("x is not an integer")
            
OR

def get_int():
    while True:
        try:
            return int(input("What's x? ))
        except ValueError:
            pass
"""

num = int(input("Enter a positive number: "))
if num < 0:
    raise ValueError("Number must be positive")
