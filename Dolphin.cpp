#include <iostream>
#include "Dolphin.hpp"

AnimalType Dolphin::getType() const 
{
  return AnimalType::Dolphin;
}

std::string Dolphin::getDisplayString() const 
{
  return "Dolphin";
}
    
void Dolphin::printInformation() const 
{
  std::cout << "Dolphin \"" << name_ << "\" of age " << age_
            << ": " << fish_eaten_per_day_ << " fish eaten per day!\n";
}

int Dolphin::getPrice() const {
  return 10000 - fish_eaten_per_day_ * 10;
}

int Dolphin::getFishEatenPerDay() const {
    return fish_eaten_per_day_;
}

void Dolphin::setFishEatenPerDay(int fish_eaten_per_day) {
    fish_eaten_per_day_ = fish_eaten_per_day;
}