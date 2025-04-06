#include <iostream>
#include "Forest.hpp"

EnclosureType Forest::getType() const 
{
    return EnclosureType::Forest;
}

std::string Forest::getDisplayString() const 
{
    return "Forest";
}

bool Forest::isAnimalAllowed(AnimalType animal) const 
{
  if ( animal == AnimalType::Gorilla )
    return true;
  else
    return false;
}

int Forest::calculateRating(const Zoo& zoo) const 
{
  int rating = 0;
  int field_size = width_ * height_;
  rating += field_size * 1;

  for(size_t i = 0; i < animals_.size(); i++){
    AnimalType type = animals_.at(i)->getType();
    if (type == AnimalType::Gorilla)
      rating += 2;
  }

  if (base_row_ == 1 || base_column_ == 1 || (base_row_ + height_ - 1) == zoo.getHeight() ||
        (base_column_ + width_ - 1) == zoo.getWidth())
    rating*= 2;

  return rating;

}