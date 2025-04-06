#include <iostream>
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
  int int_part = (int)neck_height_;
  int fraction = (int)((neck_height_ - int_part) * 100);
  float neck_height_two_decimal = int_part + 0.01 * fraction;

  std::cout << "Giraffe \"" << name_ << "\" of age " << age_
            << ": Neck height is " << neck_height_two_decimal << " m!\n" ;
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