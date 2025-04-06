#ifndef SHOP_HPP
#define SHOP_HPP
#include <vector>
#include "Animal.hpp"


class Shop{
  private:
    std::string name_;
    std::vector<Animal*> available_animals_;

  public:
    Shop(){}
    Shop(const Shop& s) = delete;
    ~Shop(){}

    bool tryLoadConfig(std::string path);
    void buy(Animal* animal);
    Animal* getAnimal(std::string name);
    void printInfo() const;

    const std::string& getName() const;
    const std::vector<Animal*>& getAvailableAnimals() const;

};

#endif