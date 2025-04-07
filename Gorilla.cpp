#include <iostream>
#include <iomanip>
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
  std::cout << std::fixed << std::setprecision(2)
            << "Gorilla \"" << name_ << "\" of age " << age_
            << ": Weight is " << weight_ << " kg!\n";
}

int Gorilla::getPrice() const {
  float a = 150 - weight_;
  if(a < 0) a = - a;
  return (int)(2000 - a);
}

float Gorilla::getWeight() const {
    return weight_;
}

void Gorilla::setWeight(float weight) {
    weight_ = weight;
}