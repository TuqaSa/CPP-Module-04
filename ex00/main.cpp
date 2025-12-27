/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsaeed < tsaeed@student.42amman.com >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 07:02:15 by tsaeed            #+#    #+#             */
/*   Updated: 2025/12/22 07:02:16 by tsaeed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int main()
{
    std::cout << "=== Testing Correct Polymorphism ===" << std::endl;
    const Animal* meta = new Animal();
    const Animal* j = new Dog();
    const Animal* i = new Cat();

    std::cout << "\n--- Type Tests ---" << std::endl;
    std::cout << "j type: " << j->getType() << std::endl;
    std::cout << "i type: " << i->getType() << std::endl;
    std::cout << "meta type: " << meta->getType() << std::endl;

    std::cout << "\n--- Sound Tests (with virtual) ---" << std::endl;
    i->makeSound();
    j->makeSound();
    meta->makeSound();

    std::cout << "\n--- Destruction ---" << std::endl;
    delete meta;
    delete j;
    delete i;

    std::cout << "\n\n=== Testing Wrong Polymorphism ===" << std::endl;
    const WrongAnimal* wrongMeta = new WrongAnimal();
    const WrongAnimal* wrongCat = new WrongCat();

    std::cout << "\n--- Type Tests ---" << std::endl;
    std::cout << "wrongCat type: " << wrongCat->getType() << std::endl;

    std::cout << "\n--- Sound Tests (WITHOUT virtual) ---" << std::endl;
    wrongCat->makeSound();
    wrongMeta->makeSound();

    std::cout << "\n--- Destruction ---" << std::endl;
    delete wrongMeta;
    delete wrongCat;

    std::cout << "\n\n=== Additional Tests ===" << std::endl;

    std::cout << "\n--- Stack Allocation Test ---" << std::endl;
    Dog stackDog;
    Cat stackCat;
    stackDog.makeSound();
    stackCat.makeSound();

    std::cout << "\n--- Copy Constructor Test ---" << std::endl;
    Dog originalDog;
    Dog copiedDog(originalDog);
    copiedDog.makeSound();

    std::cout << "\n--- Assignment Operator Test ---" << std::endl;
    Cat cat1;
    Cat cat2;
    cat2 = cat1;
    cat2.makeSound();

    std::cout << "\n--- End of Tests ---" << std::endl;

    return 0;
}
