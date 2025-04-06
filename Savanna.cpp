#include <iostream>
#include "Savanna.hpp"

EnclosureType Savanna::getType() const 
{
    return EnclosureType::Savanna;
}

std::string Savanna::getDisplayString() const 
{
    return "Savanna";
}

bool Savanna::isAnimalAllowed(AnimalType animal) const 
{
  if (animal == AnimalType::Lion || animal == AnimalType::Giraffe){
    for(size_t i = 0; i < animals_.size(); ++i){
      if(animals_.at(i)->getType() == animal){
        return true;
      }
    }

    if (animals_.size() == 0){
      return true;
    }
  }
  return false;
}

int Savanna::calculateRating(const Zoo& zoo) const 
{
  int rating = 0;
  int field_size = width_ * height_;
  rating += field_size * 2;

  int lion_quantity = 0;
  int giraffe_quantity = 0;

  for(size_t i = 0; i < animals_.size(); i++){
    AnimalType type = animals_.at(i)->getType();
    if (type == AnimalType::Lion)
      lion_quantity++;
    else if (type == AnimalType::Giraffe)
      giraffe_quantity++;
  }

  if (lion_quantity <= field_size/2 ){
    rating += lion_quantity * 4;
  } else {
    rating += lion_quantity * 2;
  }

  rating += giraffe_quantity * 3;

  if (field_size > zoo.getWidth() * zoo.getHeight() / 2)
    rating *= 2;
  
  return rating;
}
