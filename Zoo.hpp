#ifndef ZOO_HPP
#define ZOO_HPP

class Enclosure;
class Zoo;

#include "Enclosure.hpp"
#include "Shop.hpp"
#include "Command.hpp"


class Zoo{
  private:
    std::string name_;
    Shop& shop_;
    int money_;
    int width_;
    int height_;
    bool map_active_;
    std::vector<std::vector<Enclosure*>> enclosures_;

  public:
    Zoo(std::string name, Shop& shop, int money, int width, int height);
    Zoo(const Zoo &z) = delete;
    ~Zoo(){}

    void processCommand(Command command);

    std::string getName() const;
    int getMoney() const;
    int getWidth() const;
    int getHeight() const;
    bool isMapActive() const;

    int numberOfAnimals() const;
    int numberOfEmptyFields() const;
    int numberOfEmptyEnclosures() const;
    int countNeighborForests(int base_row, int base_col, int width, int height) const;

    void printMap() const;
    void commandInfo(const Command& command);
    void commandBuild(const Command& command);
    void commandBuy(const Command& command);
    void commandRate(const Command& command);
    

    
    
};

#endif