#include <iostream>
#include "Gorilla.hpp"

AnimalType Gorilla::getType() const 
{
  return AnimalType::Gorilla;
}

std::string Gorilla::getDisplayString() const 
{
  return "Gorilla";
}
    
void Gorilla::printInformation() const 
{
  int int_part = (int)weight_;
  int fraction = (int)((weight_ - int_part) * 100);
  float weight_two_decimal = int_part + 0.01 * fraction;

  std::cout << "Gorilla \"" << name_ << "\" of age " << age_
            << ": Weight is " << weight_two_decimal << " kg!\n";
}

int Gorilla::getPrice() const {
  float a = 150 - weight_;
  if(a < 0) a = - a;
  return (int)(2000 - a);
}

int Gorilla::getWeight() const {
    return weight_;
}

void Gorilla::setWeight(float weight) {
    weight_ = weight;
}