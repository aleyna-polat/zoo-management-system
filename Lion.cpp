#include <iostream>
#include "Lion.hpp"

AnimalType Lion::getType() const 
{
  return AnimalType::Lion;
}

std::string Lion::getDisplayString() const 
{
  return "Lion";
}
    
void Lion::printInformation() const 
{
  std::cout << "Lion \"" << name_ << "\" of age " << age_
            << ": Mane length is " << mane_length_ << " cm!\n";
}

int Lion::getPrice() const {
  return 5000 + mane_length_ * 100;
}

int Lion::getManeLength() const {
    return mane_length_;
}

void Lion::setManeLength(int mane_length) {
    mane_length_ = mane_length;
}