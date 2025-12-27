/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsaeed < tsaeed@student.42amman.com >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 07:07:14 by tsaeed            #+#    #+#             */
/*   Updated: 2025/12/22 07:07:15 by tsaeed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "Brain.hpp"

int main()
{
    std::cout << "=== Test 1: Cannot instantiate Animal (abstract class) ===" << std::endl;
    // This line should NOT compile if uncommented:
    // Animal* animal = new Animal(); // ERROR: cannot instantiate abstract class
    std::cout << "Animal class is now abstract - cannot be instantiated!" << std::endl;

    std::cout << "\n=== Test 2: Can still instantiate Dog and Cat ===" << std::endl;
    {
        const Animal* j = new Dog();
        const Animal* i = new Cat();

        std::cout << "\n--- Making Sounds ---" << std::endl;
        j->makeSound();
        i->makeSound();

        std::cout << "\n--- Deleting ---" << std::endl;
        delete j;
        delete i;
    }

    std::cout << "\n\n=== Test 3: Array of Animals (only Dogs and Cats) ===" << std::endl;
    {
        const int arraySize = 6;
        Animal* animals[arraySize];

        std::cout << "\n--- Creating Animals ---" << std::endl;
        for (int i = 0; i < arraySize / 2; i++)
        {
            std::cout << "\nCreating Dog " << i << std::endl;
            animals[i] = new Dog();
        }

        for (int i = arraySize / 2; i < arraySize; i++)
        {
            std::cout << "\nCreating Cat " << i << std::endl;
            animals[i] = new Cat();
        }

        std::cout << "\n--- Making Sounds ---" << std::endl;
        for (int i = 0; i < arraySize; i++)
        {
            std::cout << animals[i]->getType() << ": ";
            animals[i]->makeSound();
        }

        std::cout << "\n--- Deleting Animals ---" << std::endl;
        for (int i = 0; i < arraySize; i++)
        {
            std::cout << "\nDeleting " << animals[i]->getType() << " " << i << std::endl;
            delete animals[i];
        }
    }

    std::cout << "\n\n=== Test 4: Deep Copy Still Works ===" << std::endl;
    {
        Dog original;
        original.getBrain()->setIdea(0, "Abstract classes are cool!");

        Dog copy(original);

        std::cout << "\nOriginal Brain address: " << original.getBrain() << std::endl;
        std::cout << "Copy Brain address: " << copy.getBrain() << std::endl;
        std::cout << "Deep copy: " << (original.getBrain() != copy.getBrain() ? "YES" : "NO") << std::endl;

        std::cout << "\nOriginal idea: " << original.getBrain()->getIdea(0) << std::endl;
        std::cout << "Copy idea: " << copy.getBrain()->getIdea(0) << std::endl;
    }

    std::cout << "\n--- End of Tests ---" << std::endl;

    return 0;
}
