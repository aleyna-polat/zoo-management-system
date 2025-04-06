#include <iostream>
#include "Aquarium.hpp"
#include "Zoo.hpp"

EnclosureType Aquarium::getType() const 
{
    return EnclosureType::Aquarium;
}

std::string Aquarium::getDisplayString() const 
{
    return "Aquarium";
}

bool Aquarium::isAnimalAllowed(AnimalType animal) const 
{
  if ( animal == AnimalType::Dolphin )
    return true;
  else
    return false;
}

int Aquarium::calculateRating(const Zoo& zoo) const 
{
  int rating = 0;
  int field_size = width_ * height_;
  rating += field_size * 3;

  for(size_t i = 0; i < animals_.size(); i++){
    AnimalType type = animals_.at(i)->getType();
    if (type == AnimalType::Dolphin)
      rating += 4;
  }

  int neighbor_forests = zoo.countNeighborForests(getBaseRow(),getBaseColumn(), getWidth(), getHeight());

  rating = rating / (1 + neighbor_forests);

  return rating;
}