# CPP Module 04 - Implementation Guide

## Overview
This module implements Object-Oriented Programming concepts including:
- Subtype Polymorphism
- Abstract Classes
- Interfaces
- Deep Copy
- Virtual Functions

## Project Structure

```
CPP Module 04/
├── ex00/           # Polymorphism
├── ex01/           # Brain & Deep Copy
├── ex02/           # Abstract Class
├── ex03/           # Interfaces
├── OOP_CONCEPTS.md # Detailed concept explanations
└── README.md       # This file
```

## Compilation

Each exercise has its own Makefile. Compile with:

```bash
cd ex00  # or ex01, ex02, ex03
make
```

Flags used: `-Wall -Wextra -Werror -std=c++98`

## Running the Exercises

### Exercise 00: Polymorphism
```bash
cd ex00
make
./polymorphism
```

**What it demonstrates:**
- Virtual functions enabling polymorphism
- Correct polymorphism (Animal with virtual)
- Wrong polymorphism (WrongAnimal without virtual)
- Dynamic binding vs static binding

**Key observation:** With `virtual`, the correct derived class method is called even through a base class pointer.

### Exercise 01: Brain & Deep Copy
```bash
cd ex01
make
./brain
```

**What it demonstrates:**
- Deep copy implementation
- Copy constructor and assignment operator
- Managing dynamic memory properly
- Brain class with 100 ideas
- Testing that copies are independent

**Key observation:** After copying, modifying the original doesn't affect the copy (different memory addresses).

### Exercise 02: Abstract Class
```bash
cd ex02
make
./abstract
```

**What it demonstrates:**
- Pure virtual functions (`= 0`)
- Abstract classes cannot be instantiated
- Derived classes can still be instantiated
- All functionality from ex01 still works

**Key observation:** Try uncommenting `Animal* animal = new Animal();` in main.cpp - it won't compile!

### Exercise 03: Interfaces
```bash
cd ex03
make
./materia
```

**What it demonstrates:**
- Interface design (ICharacter, IMateriaSource)
- Abstract base class (AMateria)
- Concrete implementations (Ice, Cure, Character, MateriaSource)
- Complex object relationships
- Memory management with interfaces

**Key observation:** Multiple classes can implement the same interface, providing different behaviors.

## Memory Leak Testing

Use valgrind to check for memory leaks:

```bash
valgrind --leak-check=full ./program_name
```

All exercises should show:
```
All heap blocks were freed -- no leaks are possible
```

## Exercise Details

### ex00: Files
- `Animal.hpp/cpp` - Base class with virtual functions
- `Dog.hpp/cpp` - Derived class
- `Cat.hpp/cpp` - Derived class
- `WrongAnimal.hpp/cpp` - Base class WITHOUT virtual
- `WrongCat.hpp/cpp` - Demonstrates wrong polymorphism
- `main.cpp` - Comprehensive tests

### ex01: Files
- All files from ex00
- `Brain.hpp/cpp` - Brain class with 100 ideas
- Updated `Dog.hpp/cpp` - Now has Brain* member
- Updated `Cat.hpp/cpp` - Now has Brain* member
- Updated `main.cpp` - Tests deep copy

### ex02: Files
- Same as ex01 but:
- `Animal.hpp` - makeSound() is now pure virtual (`= 0`)
- `Animal.cpp` - No implementation for makeSound()
- Updated `main.cpp` - Tests abstract class

### ex03: Files
- `ICharacter.hpp` - Character interface
- `AMateria.hpp/cpp` - Abstract materia class
- `Ice.hpp/cpp` - Concrete ice materia
- `Cure.hpp/cpp` - Concrete cure materia
- `Character.hpp/cpp` - Character implementation
- `IMateriaSource.hpp` - Materia source interface
- `MateriaSource.hpp/cpp` - Materia source implementation
- `main.cpp` - Comprehensive tests

## Key Concepts Demonstrated

### 1. Polymorphism (ex00)
```cpp
const Animal* dog = new Dog();
dog->makeSound(); // Calls Dog::makeSound() due to virtual
```

### 2. Virtual Destructor
```cpp
class Animal {
    virtual ~Animal(); // Ensures proper cleanup
};
```

### 3. Deep Copy (ex01)
```cpp
Dog::Dog(const Dog& other)
    : Animal(other),
      brain(new Brain(*other.brain)) // Creates NEW Brain
{ }
```

### 4. Abstract Class (ex02)
```cpp
class Animal {
    virtual void makeSound() const = 0; // Pure virtual
};
```

### 5. Interface (ex03)
```cpp
class ICharacter {
    virtual ~ICharacter() {}
    virtual void equip(AMateria* m) = 0;
    // All methods pure virtual
};
```

## Orthodox Canonical Form

All classes follow OCF:
```cpp
class MyClass {
public:
    MyClass();                          // Default constructor
    MyClass(const MyClass& other);      // Copy constructor
    MyClass& operator=(const MyClass& other); // Assignment operator
    ~MyClass();                         // Destructor (virtual if base class)
};
```

## Common Issues and Solutions

### Issue: Compilation errors about abstract class
**Solution:** You're trying to instantiate an abstract class. Use a derived concrete class instead.

### Issue: Memory leaks in ex01
**Solution:** Ensure deep copy deletes old memory before allocating new in assignment operator:
```cpp
Dog& operator=(const Dog& other) {
    if (this != &other) {
        delete brain;           // Delete old
        brain = new Brain(*other.brain); // Allocate new
    }
    return *this;
}
```

### Issue: Wrong polymorphism
**Solution:** Make sure base class methods are declared `virtual`.

### Issue: Segmentation fault
**Solution:** Check for:
- Null pointer access
- Double delete
- Accessing deleted memory
- Array out of bounds

## Testing Strategy

For each exercise:

1. **Compile** - Should compile without warnings
2. **Run** - Execute the program
3. **Check output** - Verify correct behavior
4. **Memory check** - Run with valgrind
5. **Edge cases** - Test boundary conditions

## Evaluation Points

✓ Proper polymorphism implementation
✓ Virtual destructor in base classes
✓ Deep copy for classes with pointers
✓ No memory leaks
✓ Orthodox Canonical Form
✓ Abstract classes cannot be instantiated
✓ Interfaces properly define contracts
✓ Code follows C++98 standard
✓ Proper const correctness

## Additional Notes

- C++98 standard (no C++11 features)
- No using namespace std in headers
- No memory leaks allowed
- Virtual destructor mandatory for polymorphic classes
- Deep copy required for classes managing resources

## Learning Outcomes

After completing this module, you should understand:
- How polymorphism works in C++
- When and why to use virtual functions
- The importance of virtual destructors
- Deep vs shallow copy
- Abstract classes and their purpose
- Interface design patterns
- Memory management in OOP
- The Orthodox Canonical Form

## Next Steps

1. Read `OOP_CONCEPTS.md` for detailed explanations
2. Compile and run each exercise
3. Study the code and understand each concept
4. Experiment with modifications
5. Use valgrind to verify no leaks
6. Prepare for peer evaluation

Good luck! 🚀
