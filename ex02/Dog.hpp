/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Dog.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsaeed < tsaeed@student.42amman.com >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 07:06:26 by tsaeed            #+#    #+#             */
/*   Updated: 2025/12/22 07:06:40 by tsaeed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DOG_HPP
#define DOG_HPP

#include "Animal.hpp"
#include "Brain.hpp"

class Dog : public Animal
{
  private:
    Brain *brain;

  public:
    Dog ();
    Dog (const Dog &other);
    Dog &operator= (const Dog &other);
    ~Dog ();

    void makeSound () const;

    Brain *getBrain () const;
};

#endif
