#include <iostream>
#include <iomanip>
#include "Giraffe.hpp"

AnimalType Giraffe::getType() const 
{
    return AnimalType::Giraffe;
}

std::string Giraffe::getDisplayString() const 
{
    return "Giraffe";
}

void Giraffe::printInformation() const
{

  std::cout << std::fixed << std::setprecision(2)
            << "Giraffe \"" << name_ << "\" of age " << age_
            << ": Neck height is " << neck_height_ << " m!\n" ;
}

int Giraffe::getPrice() const {
  int price = (int)(4000 + neck_height_ * 1000);
  return price;
}

float Giraffe::getNeckHeight() const{
  return neck_height_;
}

void Giraffe::setNeckHeight(float height)
{
  neck_height_ = height;
}