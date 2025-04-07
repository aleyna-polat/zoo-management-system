#include <iostream>
#include "Enclosure.hpp"

Enclosure::~Enclosure() {
    for (auto a : animals_)
        delete a;
}

std::string Enclosure::getFieldString(int column, int row) const
{
  int index = (row - base_row_) * width_ + (column - base_column_);

  std::string enclosure_letter;
  EnclosureType type = getType();

  if (type == EnclosureType::Savanna) 
    enclosure_letter = "S";
  else if (type == EnclosureType::Forest) 
    enclosure_letter = "F";
  else if (type == EnclosureType::Aquarium) 
    enclosure_letter = "A";

  if (index >= 0 && index < (int)animals_.size()){
    std::string animal_represent = animals_[index]->getDisplayString().substr(0,2);
    return enclosure_letter + animal_represent;
  } else {
    return enclosure_letter + "  ";
  }
}
    
bool Enclosure::hasRoom() const
{
  return (int)animals_.size() < width_ * height_;
}
  
void Enclosure::addAnimal(Animal* animal)
{
  animals_.push_back(animal);
}

int Enclosure::getBaseColumn() const 
{
  return base_column_ ;
}
int Enclosure::getBaseRow() const 
{
  return base_row_; 
}
int Enclosure::getWidth() const 
{
  return width_;
}
int Enclosure::getHeight() const 
{
  return height_;
}
const std::vector<Animal*>& Enclosure::getAnimals() const
{
  return animals_;
}