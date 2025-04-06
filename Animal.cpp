#include <iostream>
#include "Animal.hpp"

std::string Animal::getName() const
{
  return name_;
}

int Animal::getAge() const
{
  return age_;
}