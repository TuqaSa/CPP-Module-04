/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Animal.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsaeed < tsaeed@student.42amman.com >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 07:03:04 by tsaeed            #+#    #+#             */
/*   Updated: 2025/12/22 07:05:16 by tsaeed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"

Animal::Animal () : type ("Animal")
{
    std::cout << "Animal default constructor called" << std::endl;
}

Animal::Animal (const Animal &other) : type (other.type)
{
    std::cout << "Animal copy constructor called" << std::endl;
}

Animal &
Animal::operator= (const Animal &other)
{
    std::cout << "Animal copy assignment operator called" << std::endl;
    if (this != &other)
        {
            this->type = other.type;
        }
    return *this;
}

Animal::~Animal () { std::cout << "Animal destructor called" << std::endl; }

void
Animal::makeSound () const
{
    std::cout << "Animal makes a generic animal sound!" << std::endl;
}

std::string
Animal::getType () const
{
    return this->type;
}
