#ifndef ANIMAL_HPP
#define ANIMAL_HPP

#include <string>

enum class AnimalType 
{
  Lion, 
  Giraffe, 
  Gorilla, 
  Dolphin
};

class Animal{
  protected:
    std::string name_;
    int age_;

  public:
    Animal(std::string name, int age): name_{name}, age_{age}{}
    Animal(const Animal &a) = delete;
    virtual ~Animal() = default;

    virtual AnimalType getType() const = 0;
    virtual std::string getDisplayString() const = 0;
    virtual void printInformation() const = 0;
    virtual int getPrice() const = 0;

    std::string getName() const;
    int getAge() const;

};

#endif