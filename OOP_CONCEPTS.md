# C++ Module 04 - OOP Concepts Explained

## Table of Contents
1. [Polymorphism](#polymorphism)
2. [Virtual Functions](#virtual-functions)
3. [Virtual Destructors](#virtual-destructors)
4. [Abstract Classes](#abstract-classes)
5. [Interfaces](#interfaces)
6. [Deep vs Shallow Copy](#deep-vs-shallow-copy)
7. [Orthodox Canonical Form](#orthodox-canonical-form)

---

## 1. Polymorphism

**What is Polymorphism?**
Polymorphism means "many forms". In OOP, it allows objects of different classes to be treated as objects of a common base class. The appropriate method is called based on the actual object type at runtime.

**Example from ex00:**
```cpp
const Animal* j = new Dog();
const Animal* i = new Cat();

j->makeSound(); // Outputs: "Woof! Woof!" (Dog's sound)
i->makeSound(); // Outputs: "Meow! Meow!" (Cat's sound)
```

**Key Points:**
- The pointer type is `Animal*`, but the objects are `Dog` and `Cat`
- The correct `makeSound()` is called based on the actual object type
- This is called **runtime polymorphism** or **dynamic binding**

**Why is it useful?**
- Write generic code that works with base class pointers
- Add new derived classes without changing existing code
- Implement flexible and extensible systems

---

## 2. Virtual Functions

**What are Virtual Functions?**
Virtual functions enable polymorphism. They allow a derived class to override a base class method, and the correct version is called at runtime.

**Syntax:**
```cpp
class Animal {
public:
    virtual void makeSound() const;  // Virtual function
};

class Dog : public Animal {
public:
    void makeSound() const;  // Overrides Animal::makeSound()
};
```

**With vs Without Virtual:**

**WITH virtual (correct):**
```cpp
class Animal {
public:
    virtual void makeSound() const { cout << "Generic sound"; }
};

const Animal* animal = new Dog();
animal->makeSound(); // Calls Dog::makeSound() ✓
```

**WITHOUT virtual (wrong):**
```cpp
class WrongAnimal {
public:
    void makeSound() const { cout << "Wrong sound"; }  // Not virtual!
};

const WrongAnimal* animal = new WrongCat();
animal->makeSound(); // Calls WrongAnimal::makeSound() ✗
```

**Key Points:**
- Use `virtual` keyword in base class
- Enables dynamic dispatch (runtime decision)
- Without `virtual`, static dispatch occurs (compile-time decision)

---

## 3. Virtual Destructors

**Why do we need virtual destructors?**
When deleting an object through a base class pointer, the destructor must be virtual to ensure proper cleanup of derived class resources.

**Without Virtual Destructor (Memory Leak):**
```cpp
class Animal {
public:
    ~Animal() { }  // NOT virtual - DANGEROUS!
};

class Dog : public Animal {
private:
    Brain* brain;
public:
    ~Dog() { delete brain; }  // This won't be called!
};

Animal* dog = new Dog();
delete dog;  // Only ~Animal() is called, brain leaks! ✗
```

**With Virtual Destructor (Correct):**
```cpp
class Animal {
public:
    virtual ~Animal() { }  // Virtual destructor
};

class Dog : public Animal {
private:
    Brain* brain;
public:
    ~Dog() { delete brain; }  // This WILL be called!
};

Animal* dog = new Dog();
delete dog;  // Calls ~Dog(), then ~Animal() ✓
```

**Rule:** Always make the destructor virtual in base classes that are meant to be inherited!

---

## 4. Abstract Classes

**What is an Abstract Class?**
An abstract class is a class that cannot be instantiated. It exists only to be inherited from. A class becomes abstract when it has at least one pure virtual function.

**Pure Virtual Function Syntax:**
```cpp
class Animal {
public:
    virtual void makeSound() const = 0;  // Pure virtual function
};
```

The `= 0` makes it a pure virtual function.

**Example from ex02:**
```cpp
class Animal {
public:
    virtual void makeSound() const = 0;  // Pure virtual
};

// This will NOT compile:
Animal animal;  // ERROR: cannot instantiate abstract class

// This WILL compile:
Animal* dog = new Dog();  // OK: Dog is concrete
```

**Why use Abstract Classes?**
- Prevent instantiation of incomplete base classes
- Enforce that derived classes implement specific methods
- Define a contract that derived classes must follow
- Model concepts that don't make sense on their own (e.g., "Animal" without specifying which kind)

**Key Points:**
- At least one pure virtual function makes a class abstract
- Cannot create objects of abstract classes
- Can have pointers/references to abstract classes
- Derived classes must implement all pure virtual functions to be concrete

---

## 5. Interfaces

**What is an Interface?**
An interface is a pure abstract class with only pure virtual functions and no data members. It defines a contract that implementing classes must follow.

**Interface Example from ex03:**
```cpp
class ICharacter {
public:
    virtual ~ICharacter() {}
    virtual std::string const & getName() const = 0;
    virtual void equip(AMateria* m) = 0;
    virtual void unequip(int idx) = 0;
    virtual void use(int idx, ICharacter& target) = 0;
};
```

**Implementing an Interface:**
```cpp
class Character : public ICharacter {
private:
    std::string name;
    AMateria* inventory[4];

public:
    // Must implement ALL interface methods
    std::string const & getName() const { return name; }
    void equip(AMateria* m) { /* implementation */ }
    void unequip(int idx) { /* implementation */ }
    void use(int idx, ICharacter& target) { /* implementation */ }
};
```

**Why use Interfaces?**
- Define contracts independent of implementation
- Enable multiple inheritance of behavior (C++ allows multiple interface inheritance)
- Decouple interface from implementation
- Make code more testable and maintainable

**Interface vs Abstract Class:**
| Interface | Abstract Class |
|-----------|---------------|
| Only pure virtual functions | Can have regular functions |
| No data members | Can have data members |
| No implementation | Can have partial implementation |
| Multiple inheritance friendly | Can complicate multiple inheritance |

**Naming Convention:**
- Interfaces often start with "I" (e.g., `ICharacter`, `IMateriaSource`)
- Abstract classes often start with "A" (e.g., `AMateria`)

---

## 6. Deep vs Shallow Copy

**What's the difference?**

### Shallow Copy
Copies the values of data members directly. For pointers, only the address is copied, not the pointed-to data.

```cpp
class Dog {
private:
    Brain* brain;
public:
    // Default copy constructor (SHALLOW COPY)
    Dog(const Dog& other) : brain(other.brain) { }
};

Dog dog1;
Dog dog2(dog1);  // dog1.brain == dog2.brain (SAME ADDRESS!)
```

**Problem:** Both objects point to the same `Brain`. When one is deleted, the other has a dangling pointer!

### Deep Copy
Creates new copies of dynamically allocated memory. Each object has its own independent data.

```cpp
class Dog {
private:
    Brain* brain;
public:
    // Deep copy constructor
    Dog(const Dog& other) : brain(new Brain(*other.brain)) { }

    // Deep copy assignment operator
    Dog& operator=(const Dog& other) {
        if (this != &other) {
            delete brain;  // Delete old data
            brain = new Brain(*other.brain);  // Create new copy
        }
        return *this;
    }

    ~Dog() {
        delete brain;  // Safe to delete
    }
};

Dog dog1;
Dog dog2(dog1);  // dog1.brain != dog2.brain (DIFFERENT ADDRESSES!)
```

**When do you need Deep Copy?**
- When your class has pointer members
- When your class manages dynamic memory
- When your class has resources (file handles, network connections, etc.)

**Testing Deep Copy (from ex01):**
```cpp
Dog original;
original.getBrain()->setIdea(0, "Original idea");

Dog copy(original);

// Verify different addresses (deep copy)
std::cout << "Original Brain: " << original.getBrain() << std::endl;
std::cout << "Copy Brain: " << copy.getBrain() << std::endl;

// Modify original
original.getBrain()->setIdea(0, "Modified idea");

// Copy should NOT change (proves deep copy)
std::cout << "Copy idea: " << copy.getBrain()->getIdea(0) << std::endl;
// Still prints: "Original idea"
```

---

## 7. Orthodox Canonical Form

**What is the Orthodox Canonical Form?**
The Orthodox Canonical Form (OCF) is a set of four special member functions that every class should define when dealing with resource management.

**The Four Functions:**
```cpp
class MyClass {
public:
    // 1. Default Constructor
    MyClass();

    // 2. Copy Constructor
    MyClass(const MyClass& other);

    // 3. Copy Assignment Operator
    MyClass& operator=(const MyClass& other);

    // 4. Destructor
    ~MyClass();
};
```

### 1. Default Constructor
Creates an object with no arguments.

```cpp
Brain::Brain() {
    for (int i = 0; i < 100; i++)
        ideas[i] = "";
}
```

### 2. Copy Constructor
Creates a new object as a copy of an existing object.

```cpp
Brain::Brain(const Brain& other) {
    for (int i = 0; i < 100; i++)
        ideas[i] = other.ideas[i];
}
```

**When is it called?**
```cpp
Brain brain1;
Brain brain2(brain1);     // Copy constructor
Brain brain3 = brain1;    // Copy constructor (NOT assignment!)
```

### 3. Copy Assignment Operator
Copies the contents of one existing object to another existing object.

```cpp
Brain& Brain::operator=(const Brain& other) {
    if (this != &other) {  // Self-assignment check
        for (int i = 0; i < 100; i++)
            ideas[i] = other.ideas[i];
    }
    return *this;
}
```

**When is it called?**
```cpp
Brain brain1;
Brain brain2;
brain2 = brain1;  // Assignment operator
```

**Self-Assignment Check:**
```cpp
if (this != &other) { ... }
```
This prevents problems when doing: `object = object;`

### 4. Destructor
Cleans up resources when an object is destroyed.

```cpp
Dog::~Dog() {
    delete brain;  // Clean up dynamic memory
}
```

**When is it called?**
- When object goes out of scope
- When `delete` is called on a pointer
- When program ends

### Why is OCF Important?

**Without proper OCF (BAD):**
```cpp
Dog dog1;
Dog dog2 = dog1;  // Shallow copy (compiler-generated)
// Both point to same Brain
// When one is destroyed, the other has dangling pointer
// CRASH!
```

**With proper OCF (GOOD):**
```cpp
Dog dog1;
Dog dog2 = dog1;  // Deep copy (your implementation)
// Each has its own Brain
// Safe destruction
// No crashes!
```

### Rule of Three/Five

**Rule of Three (C++98):**
If you need to define one of these three, you probably need to define all three:
1. Destructor
2. Copy Constructor
3. Copy Assignment Operator

**When do you need it?**
- Class manages resources (memory, files, sockets)
- Class has pointer members
- Default behavior (shallow copy) is not appropriate

---

## Summary of Key Concepts

| Concept | Purpose | Example Use Case |
|---------|---------|-----------------|
| **Polymorphism** | Treat different types uniformly | Array of Animals containing Dogs and Cats |
| **Virtual Functions** | Enable runtime method selection | Animal::makeSound() calls correct version |
| **Virtual Destructor** | Ensure proper cleanup through base pointer | Delete Dog through Animal* |
| **Abstract Class** | Prevent instantiation of base class | Can't create Animal, only Dog/Cat |
| **Interface** | Define pure contract | ICharacter defines what a character must do |
| **Deep Copy** | Independent copies of objects | Each Dog has its own Brain |
| **Orthodox Canonical Form** | Proper resource management | Dog properly copies/destroys its Brain |

---

## Common Mistakes to Avoid

1. **Forgetting virtual destructor** → Memory leaks
2. **Shallow copy with pointers** → Double delete, dangling pointers
3. **No self-assignment check** → Crash on `obj = obj`
4. **Forgetting to delete in assignment operator** → Memory leak
5. **Not using virtual for polymorphism** → Wrong function called
6. **Instantiating abstract classes** → Compilation error

---

## Best Practices

1. **Always make base class destructors virtual**
2. **Implement deep copy for classes with pointers**
3. **Check for self-assignment in assignment operator**
4. **Follow the Rule of Three consistently**
5. **Use interfaces (pure abstract classes) for contracts**
6. **Test polymorphism with base class pointers**
7. **Verify deep copy by checking addresses**
8. **Use const correctness** (`const` methods, `const` parameters)

---

## Testing Your Understanding

Run each exercise and observe:

**ex00:**
- Compare Animal vs WrongAnimal behavior
- See how virtual enables polymorphism

**ex01:**
- Verify deep copy by comparing addresses
- Test that modifying one object doesn't affect the copy
- Ensure no memory leaks with valgrind

**ex02:**
- Try to instantiate Animal (should fail to compile)
- Verify Dog and Cat still work
- See that abstract classes enforce implementation

**ex03:**
- See how interfaces define contracts
- Observe multiple classes implementing same interface
- Test complex object relationships

---

## Additional Resources

To deepen your understanding:
- Read about **vtables** (how virtual functions work internally)
- Learn about **RTTI** (Run-Time Type Information)
- Study **multiple inheritance** and the **diamond problem**
- Explore **smart pointers** (modern C++ alternative to raw pointers)

Good luck with your C++ journey! 🚀
