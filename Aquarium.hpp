#ifndef AQUARIUM_HPP
#define AQUARIUM_HPP
#include "Enclosure.hpp"

class Aquarium : public Enclosure{
  public:
    Aquarium(int base_column, int base_row, int width, int height)
      : Enclosure{base_column, base_row, width, height} {}

    Aquarium(const Aquarium &a) = delete;
    ~Aquarium() override = default;

    EnclosureType getType() const override;
    std::string getDisplayString() const override;
    bool isAnimalAllowed(AnimalType animal) const override;
    int calculateRating(const Zoo& zoo) const override;

};

#endif