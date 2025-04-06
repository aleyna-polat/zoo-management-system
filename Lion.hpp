#ifndef LION_HPP
#define LION_HPP
#include "Animal.hpp"

class Lion : public Animal{
  private:
    int mane_length_;
  
  public:
    Lion(std::string name, int age, int mane_length) 
      : Animal{name, age}, mane_length_{mane_length} {}
    Lion(const Lion &l) = delete;
    ~Lion() override {}

    AnimalType getType() const override;
    std::string getDisplayString() const override;
    void printInformation() const override;
    int getPrice() const override;

    int getManeLength() const;
    void setManeLength(int mane_length);
};

#endif