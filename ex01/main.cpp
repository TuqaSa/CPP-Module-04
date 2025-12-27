/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsaeed < tsaeed@student.42amman.com >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 07:05:01 by tsaeed            #+#    #+#             */
/*   Updated: 2025/12/22 07:05:02 by tsaeed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "Brain.hpp"

int main()
{
    std::cout << "=== Basic Tests from Subject ===" << std::endl;
    {
        const Animal* j = new Dog();
        const Animal* i = new Cat();

        delete j;
        delete i;
    }

    std::cout << "\n\n=== Array of Animals Test ===" << std::endl;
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

    std::cout << "\n\n=== Deep Copy Test for Dog ===" << std::endl;
    {
        Dog original;
        original.getBrain()->setIdea(0, "Chase the cat!");
        original.getBrain()->setIdea(1, "Eat treats!");

        std::cout << "\n--- Creating Copy ---" << std::endl;
        Dog copy(original);

        std::cout << "\n--- Verifying Deep Copy ---" << std::endl;
        std::cout << "Original Brain address: " << original.getBrain() << std::endl;
        std::cout << "Copy Brain address: " << copy.getBrain() << std::endl;
        std::cout << "Addresses are different: " << (original.getBrain() != copy.getBrain() ? "YES (Deep Copy!)" : "NO (Shallow Copy!)") << std::endl;

        std::cout << "\n--- Original ideas ---" << std::endl;
        std::cout << "Idea 0: " << original.getBrain()->getIdea(0) << std::endl;
        std::cout << "Idea 1: " << original.getBrain()->getIdea(1) << std::endl;

        std::cout << "\n--- Copy ideas ---" << std::endl;
        std::cout << "Idea 0: " << copy.getBrain()->getIdea(0) << std::endl;
        std::cout << "Idea 1: " << copy.getBrain()->getIdea(1) << std::endl;

        std::cout << "\n--- Modifying Original ---" << std::endl;
        original.getBrain()->setIdea(0, "Sleep all day!");

        std::cout << "Original Idea 0 (changed): " << original.getBrain()->getIdea(0) << std::endl;
        std::cout << "Copy Idea 0 (should NOT change): " << copy.getBrain()->getIdea(0) << std::endl;
    }

    std::cout << "\n\n=== Deep Copy Test for Cat ===" << std::endl;
    {
        Cat original;
        original.getBrain()->setIdea(0, "Ignore humans");
        original.getBrain()->setIdea(1, "Knock things off tables");

        std::cout << "\n--- Creating Copy with Assignment Operator ---" << std::endl;
        Cat copy;
        copy = original;

        std::cout << "\n--- Verifying Deep Copy ---" << std::endl;
        std::cout << "Original Brain address: " << original.getBrain() << std::endl;
        std::cout << "Copy Brain address: " << copy.getBrain() << std::endl;
        std::cout << "Addresses are different: " << (original.getBrain() != copy.getBrain() ? "YES (Deep Copy!)" : "NO (Shallow Copy!)") << std::endl;

        std::cout << "\n--- Original ideas ---" << std::endl;
        std::cout << "Idea 0: " << original.getBrain()->getIdea(0) << std::endl;
        std::cout << "Idea 1: " << original.getBrain()->getIdea(1) << std::endl;

        std::cout << "\n--- Copy ideas ---" << std::endl;
        std::cout << "Idea 0: " << copy.getBrain()->getIdea(0) << std::endl;
        std::cout << "Idea 1: " << copy.getBrain()->getIdea(1) << std::endl;

        std::cout << "\n--- Modifying Original ---" << std::endl;
        original.getBrain()->setIdea(0, "Be adorable");

        std::cout << "Original Idea 0 (changed): " << original.getBrain()->getIdea(0) << std::endl;
        std::cout << "Copy Idea 0 (should NOT change): " << copy.getBrain()->getIdea(0) << std::endl;
    }

    std::cout << "\n--- End of Tests ---" << std::endl;

    return 0;
}
