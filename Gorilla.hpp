#ifndef GORILLA_HPP
#define GORILLA_HPP
#include "Animal.hpp"

class Gorilla : public Animal{
  private:
    float weight_;

  public:
    Gorilla(std::string name, int age, float weight) 
      : Animal{name, age}, weight_{weight} {}
    Gorilla(const Gorilla &g) = delete;
    ~Gorilla() override {}

    AnimalType getType() const override;
    std::string getDisplayString() const override;
    void printInformation() const override;
    int getPrice() const override;

    float getWeight() const;
    void setWeight(float weight);
};

#endif