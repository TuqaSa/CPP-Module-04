/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsaeed < tsaeed@student.42amman.com >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 07:08:46 by tsaeed            #+#    #+#             */
/*   Updated: 2025/12/22 07:08:48 by tsaeed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AMateria.hpp"
#include "Ice.hpp"
#include "Cure.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include "IMateriaSource.hpp"
#include "MateriaSource.hpp"

int main()
{
    std::cout << "=== Test from Subject ===" << std::endl;
    {
        IMateriaSource* src = new MateriaSource();
        src->learnMateria(new Ice());
        src->learnMateria(new Cure());

        ICharacter* me = new Character("me");

        AMateria* tmp;
        tmp = src->createMateria("ice");
        me->equip(tmp);
        tmp = src->createMateria("cure");
        me->equip(tmp);

        ICharacter* bob = new Character("bob");

        me->use(0, *bob);
        me->use(1, *bob);

        delete bob;
        delete me;
        delete src;
    }

    std::cout << "\n\n=== Test 2: Full Inventory ===" << std::endl;
    {
        IMateriaSource* src = new MateriaSource();
        src->learnMateria(new Ice());
        src->learnMateria(new Cure());

        ICharacter* hero = new Character("Hero");

        // Fill all 4 slots
        hero->equip(src->createMateria("ice"));
        hero->equip(src->createMateria("cure"));
        hero->equip(src->createMateria("ice"));
        hero->equip(src->createMateria("cure"));

        // Try to equip a 5th item (should be ignored)
        std::cout << "\nTrying to equip 5th item (should be ignored):" << std::endl;
        AMateria* extra = src->createMateria("ice");
        hero->equip(extra);
        delete extra; // Clean up since it wasn't equipped

        ICharacter* enemy = new Character("Enemy");

        std::cout << "\nUsing all 4 materias:" << std::endl;
        hero->use(0, *enemy);
        hero->use(1, *enemy);
        hero->use(2, *enemy);
        hero->use(3, *enemy);

        delete enemy;
        delete hero;
        delete src;
    }

    std::cout << "\n\n=== Test 3: Unequip and Floor Management ===" << std::endl;
    {
        IMateriaSource* src = new MateriaSource();
        src->learnMateria(new Ice());

        ICharacter* character = new Character("Warrior");

        AMateria* ice = src->createMateria("ice");
        character->equip(ice);

        std::cout << "Using materia before unequip:" << std::endl;
        ICharacter* target = new Character("Target");
        character->use(0, *target);

        std::cout << "\nUnequipping materia at slot 0:" << std::endl;
        character->unequip(0);

        std::cout << "Trying to use unequipped slot (should do nothing):" << std::endl;
        character->use(0, *target);

        // Clean up the unequipped materia (it's on the "floor")
        delete ice;

        delete target;
        delete character;
        delete src;
    }

    std::cout << "\n\n=== Test 4: Deep Copy of Character ===" << std::endl;
    {
        IMateriaSource* src = new MateriaSource();
        src->learnMateria(new Ice());
        src->learnMateria(new Cure());

        Character* original = new Character("Original");
        original->equip(src->createMateria("ice"));
        original->equip(src->createMateria("cure"));

        std::cout << "\nCreating deep copy of character:" << std::endl;
        Character* copy = new Character(*original);

        ICharacter* target = new Character("Target");

        std::cout << "\nOriginal character using materias:" << std::endl;
        original->use(0, *target);
        original->use(1, *target);

        std::cout << "\nCopy character using materias:" << std::endl;
        copy->use(0, *target);
        copy->use(1, *target);

        std::cout << "\nDeleting original (copy should still work):" << std::endl;
        delete original;

        std::cout << "\nCopy still works:" << std::endl;
        copy->use(0, *target);

        delete target;
        delete copy;
        delete src;
    }

    std::cout << "\n\n=== Test 5: Unknown Materia Type ===" << std::endl;
    {
        IMateriaSource* src = new MateriaSource();
        src->learnMateria(new Ice());

        std::cout << "Creating known materia type (ice):" << std::endl;
        AMateria* ice = src->createMateria("ice");
        if (ice)
        {
            std::cout << "Successfully created: " << ice->getType() << std::endl;
            delete ice;
        }

        std::cout << "\nCreating unknown materia type (fire):" << std::endl;
        AMateria* fire = src->createMateria("fire");
        if (!fire)
            std::cout << "Failed to create 'fire' (as expected - returns 0)" << std::endl;

        delete src;
    }

    std::cout << "\n\n=== Test 6: MateriaSource Learning Limit ===" << std::endl;
    {
        MateriaSource* src = new MateriaSource();

        std::cout << "Learning 4 materias (max capacity):" << std::endl;
        src->learnMateria(new Ice());
        src->learnMateria(new Cure());
        src->learnMateria(new Ice());
        src->learnMateria(new Cure());

        std::cout << "\nTrying to learn 5th materia (should be handled):" << std::endl;
        src->learnMateria(new Ice());

        delete src;
    }

    std::cout << "\n--- End of Tests ---" << std::endl;

    return 0;
}
