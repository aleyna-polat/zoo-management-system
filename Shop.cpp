#include <iostream>
#include <fstream>
#include "Shop.hpp"
#include "Utils.hpp"
#include "Lion.hpp"
#include "Giraffe.hpp"
#include "Gorilla.hpp"
#include "Dolphin.hpp"

Shop::~Shop() {
    for (Animal* a : available_animals_) {
        delete a;
    }
}


bool Shop::tryLoadConfig(std::string path){
  std::ifstream file(path);
  if(!file.is_open()) return false;
  
  std::string line;

  std::getline(file, line);
  if (line != "OOP") return false;

  std::getline(file, name_);
  
  while (std::getline(file, line)) {
    std::string name, type, age_str, other_str;

    auto cut1 = line.find(';');
    auto cut2 = line.find(';', cut1 + 1);
    auto cut3 = line.find(';', cut2 + 1);

    if (cut1 == std::string::npos || cut2 == std::string::npos || cut3 == std::string::npos)
      continue;

    name = line.substr(0, cut1);
    type = line.substr(cut1 + 1, cut2 - cut1 - 1);
    age_str = line.substr(cut2 + 1, cut3 - cut2 - 1);
    other_str = line.substr(cut3 + 1);

    int age;
    if(!Utils::decimalStringToInt(age_str, age)) continue;

    Animal* animal = nullptr;

    if (type == "Lion") {
      int mane;
      if (!Utils::decimalStringToInt(other_str, mane)) continue;
      animal = new Lion(name, age, mane);
            
    } else if (type == "Giraffe") {
      float neck;
      if (!Utils::decimalStringToFloat(other_str, neck)) continue;
      animal = new Giraffe(name, age, neck);
            
    } else if (type == "Gorilla") {
      float weight;
      if (!Utils::decimalStringToFloat(other_str, weight)) continue;
      animal = new Gorilla(name, age, weight);
    } else if (type == "Dolphin") {
      int fish;
      if (!Utils::decimalStringToInt(other_str, fish)) continue;
      animal = new Dolphin(name, age, fish);        
    }

    if (animal != nullptr) {
      available_animals_.push_back(animal);
    }
  }

  return true;
}

void Shop::buy(Animal* animal) 
{
  for(size_t i = 0; i < available_animals_.size(); i++){
    if(available_animals_[i] == animal){
      available_animals_.erase(available_animals_.begin()+i);
      return;
    }
  }  
}

Animal* Shop::getAnimal(std::string name) 
{
  for (size_t i = 0; i < name.length(); ++i) {
        if (name[i] >= 'A' && name[i] <= 'Z') {
            name[i] = name[i] + ('a' - 'A');
        }
    }

  for (size_t i = 0; i < available_animals_.size(); ++i) {
    std::string a_name = available_animals_.at(i)->getName();

    for (size_t j = 0; j < a_name.length(); ++j) {
            if (a_name[j] >= 'A' && a_name[j] <= 'Z') {
                a_name[j] = a_name[j] + ('a' - 'A');
            }
        } 

    if(a_name == name){
      return available_animals_.at(i);
    }
  }

  return nullptr;
}

void Shop::printInfo() const 
{
  std::cout << "Welcome to the \"" << name_ << "\"!\n\n";

    std::cout << "The following are our prices for the given enclosure types per field:\n";
    std::cout << "- Savanna:   1000 coins\n";
    std::cout << "- Forest:    3000 coins\n";
    std::cout << "- Aquarium: 10000 coins\n\n";
    
    std::cout << "We have the following animals for sale:\n";
    if (available_animals_.size() > 0) {
      for (size_t i = 0; i < available_animals_.size(); ++i) {
        Animal* a = available_animals_[i];
        std::cout << "- " << a->getDisplayString() << " \"" << a->getName() << "\": "
                  << a->getPrice() << " coins\n";
        }
    }
}

const std::string& Shop::getName() const{
  return name_;
}
const std::vector<Animal*>& Shop::getAvailableAnimals() const{
  return  available_animals_;
}