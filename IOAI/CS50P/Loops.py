i = 3
while i > 0:
    # do
    i += 1

for _ in [0, 1, 2]: # SAME AS for _ in range(3): -> range(k) is a list
    print("text")

print("text\n" * 3, end="")

# taking input as required
while True:
    n = int(input("What is n? "))
    if n > 0:
        break # continue and break keywords exist
    
#list
students = ["Hermione", "Harry", "Ron"]
print(students[0])

for student in students:
    print(student)
    
for i in range(len(students)):
    print(i + 1, students[i])
    
# dictionary <-> unordered_map
# NOTE unlike c++ unordered_map, dictionary in python preserves insertion order
magicians = {"Hermione" : "Gryffindor",
            "Harry" : "Gryffindor",
            "Ron" : "Gryffindor",
            "Draco" : "Slytherin", # trailing comma is allowed and often better and safer
    }

for magician in magicians:
    print(magician, magicians[magician], sep = ", ")
    
hogwarts = [
    {"name" : "Hermione", "house" : "Gryffindor", "patronus" : "Otter"},
    {"name" : "Harry", "house" : "Gryffindor", "patronus" : "Stag"},
    {"name" : "Ron", "house" : "Gryffindor", "patronus" : "Jack Russell terrier"},
    {"name" : "Draco", "house" : "Slytherin", "patronus" : None}, # None prints "None"
]

for student in students:
    print(student["name"], student["house"], student["patronus"], sep = ", ")

def print_square(size):
    for i in range(size):
        for j in range(size):
            print("#", end = "")
        print() # prints newline
        
        """
        We could also do:
        
        print("#" * width)
        """
        

