#include <iostream>

#include "Zoo.hpp"
#include "Utils.hpp"
#include "Savanna.hpp"
#include "Aquarium.hpp"
#include "Forest.hpp"

Zoo::~Zoo() {
    std::vector<Enclosure*> deleted;
    for (int r = 0; r < height_; ++r) {
        for (int c = 0; c < width_; ++c) {
            Enclosure* e = enclosures_[r][c];
            if (e) {
                bool already_deleted = false;
                for (Enclosure* d : deleted) {
                    if (d == e) {
                        already_deleted = true;
                        break;
                    }
                }
                if (!already_deleted) {
                    deleted.push_back(e);
                    delete e;
                }
            }
        }
    }
}


Zoo::Zoo(std::string name, Shop& shop, int money, int width, int height)
    : name_(name), shop_(shop), money_(money), width_(width), height_(height), map_active_(true)
    {
    enclosures_ = std::vector<std::vector<Enclosure*>>(height, std::vector<Enclosure*>(width, nullptr));
    std::cout << "\nWelcome to your Zoo \"" << name_ << "\"!\n";
    std::cout << "This zoo has a size of " << width_ << " x " << height_ << "!\n";
    printMap();

    }

std::string Zoo::getName() const { return name_; }
int Zoo::getMoney() const { return money_; }
int Zoo::getWidth() const { return width_; }
int Zoo::getHeight() const { return height_; }
bool Zoo::isMapActive() const { return map_active_; }

int Zoo::numberOfAnimals() const{
    std::vector<Enclosure*> checked;
    int count = 0;
    for (int i = 0; i < height_; ++i) {
        for (int j = 0; j < width_; ++j) {
            Enclosure* e = enclosures_[i][j];
            if (!e) continue;

            bool found = false;
            for (Enclosure* x : checked) {
                if (x == e) { 
                    found = true; 
                    break; 
                }
            }
            if (found) continue;

            checked.push_back(e);
            count += e->getAnimals().size();
        }
    }
    return count;
}
int Zoo::numberOfEmptyFields() const{
    int count = 0;
    for (int row = 0; row < height_; ++row) {
        for (int col = 0; col < width_; ++col) {
            if (enclosures_[row][col] == nullptr) count++;
        }
    }
    return count;
}
int Zoo::numberOfEmptyEnclosures() const{
    std::vector<Enclosure*> checked;
    int count = 0;
    for (int i = 0; i < height_; ++i) {
        for (int j = 0; j < width_; ++j) {
            Enclosure* e = enclosures_[i][j];
            if (!e) continue;

            bool found = false;
            for (Enclosure* x : checked) {
                if (x == e) { 
                    found = true; 
                    break; 
                }
            }
            if (found) continue;

            checked.push_back(e);
            if (e->getAnimals().empty()) count++;
        }
    }

    return count;

}


void Zoo::processCommand(Command command){
     switch (command.getType()) {
        case CommandType::SHOP:
            if (!command.getParameters().empty()) {
                std::cout << "[ERROR] Wrong number of parameters for this command!\n";
                break;
            }
            shop_.printInfo();
            break;
        case CommandType::INFO:
            commandInfo(command);
            break;
        case CommandType::MAP:
            if (!command.getParameters().empty()) {
                std::cout << "[ERROR] Wrong number of parameters for this command!\n";
                break; 
            }

            map_active_ = !map_active_;
            if (map_active_) {
            printMap();
            }
            break;
        case CommandType::BUILD:
            commandBuild(command);
            break;
        case CommandType::BUY:
            commandBuy(command);
            break;
        
        case CommandType::RATE:
            commandRate(command);
            break;
        case CommandType::INVALID:
            std::cout << "[ERROR] Entered command not found!\n";
            break;
        case CommandType::WRONG_PARAM:
            std::cout << "[ERROR] Wrong number of parameters for this command!\n";
            break;
        default:
            break;
    }

}

void Zoo::printMap() const {
    if (!map_active_) return;

    // first row  1   2   3
    std::cout << "\n    ";
    for (int col = 0; col < width_; ++col) {
        std::cout << col + 1;
        if (col + 1 < width_) std::cout << "   ";
        else std::cout << "  ";
    }
    std::cout << "\n";

    for (int row = 0; row < height_; ++row) {
        //Top line
        std::cout << "  +";
        for (int col = 0; col < width_; ++col) {
            Enclosure* current = enclosures_[row][col];
            bool isTopEdge = (row == 0);
            bool isEnclosureTop = (current && row == current->getBaseRow());
            bool isEnclosureBottom = false;
            if(row > 0){
                Enclosure* past = enclosures_[row-1][col];
                isEnclosureBottom = (past && row == past->getBaseRow() + past->getHeight());
            }
            if (isTopEdge || isEnclosureTop || isEnclosureBottom)
                std::cout << "---";
            else
                std::cout << "   ";
            std::cout << "+";
        }
        std::cout << "\n";

        // Content row
        std::cout << row + 1 << " |"; //row number
        for (int col = 0; col < width_; ++col) {
            Enclosure* e = enclosures_[row][col];
            if (e)
                std::cout << e->getFieldString(col, row);
            else
                std::cout << "   ";

            if (col < width_ - 1) {
                Enclosure* next = enclosures_[row][col + 1];
                std::cout << (e != next ? "|" : " ");
            } else {
                std::cout << "|";
            }
        }
        std::cout << "\n";
    }

    // FINAL bottom line (always full line)
    std::cout << "  +";
    for (int col = 0; col < width_; ++col) {
        std::cout << "---+";
    }
    std::cout << "\n";
}




void Zoo::commandInfo(const Command& command){
    const auto& parameters = command.getParameters();

    if (!(parameters.empty() || parameters.size() == 2)) {
        std::cout << "[ERROR] Wrong number of parameters for this command!\n";
        return;
    }

    if (parameters.empty()) {
        std::cout << "Zoo Name: " << name_ << "\n";
        std::cout << "Money: " << money_ << " coin(s)\n";
        std::cout << "Number of Animals: " << numberOfAnimals() << "\n";
        std::cout << "Empty fields: " << numberOfEmptyFields() << "\n";
        std::cout << "Empty enclosures: " << numberOfEmptyEnclosures() << "\n";
        return;
    }

    int col, row;
    if (!Utils::decimalStringToInt(parameters.at(0), col) || !Utils::decimalStringToInt(parameters.at(1), row)) {
        std::cout << "[ERROR] Invalid field position!\n";
        return;
    }

    col -= 1; row -= 1;
    if (col < 0 || col >= width_ || row < 0 || row >= height_) {
        std::cout << "[ERROR] Invalid field position!\n";
        return;
    }

    Enclosure* e = enclosures_[row][col];
    if (!e) {
        std::cout << "[ERROR] Field is not part of an enclosure!\n";
        return;
    }

    std::cout << "Enclosure: " << e->getDisplayString() << "\n";
    std::cout << "List of inhabitants:\n";
    const auto& animals = e->getAnimals();
    if (!animals.empty()) {    
        for (const auto* animal : animals) {
            std::cout << "- ";
            animal->printInformation();
        }
    }


}

void Zoo::commandBuild(const Command& command) {
    const auto& p = command.getParameters();
    
    if (p.size() != 5) {
        std::cout << "[ERROR] Wrong number of parameters for this command!\n";
        return;
    }

    std::string type = p[0];
    int col, row, w, h;

    bool isValidCol = Utils::decimalStringToInt(p[1], col);
    bool isValidRow = Utils::decimalStringToInt(p[2], row);
    bool isValidWidth = Utils::decimalStringToInt(p[3], w);
    bool isValidHeight = Utils::decimalStringToInt(p[4], h);

    if(type != "savanna" && type != "forest" && type != "aquarium"){
        std::cout << "[ERROR] No enclosure with given type!\n";
        return;
    }
    
    if (!isValidCol || !isValidRow) {
        std::cout << "[ERROR] Invalid field position!\n";
        return;
    }

    if (col < 1 || row < 1) {
        std::cout << "[ERROR] Invalid field position!\n";
        return;
    }
    
    if (!isValidWidth || !isValidHeight || w <= 0 || h <= 0) {
        std::cout << "[ERROR] Invalid width or height!\n";
        return;
    }    

    col--; row--;

    int cost = 0;
    if (type == "savanna") 
        cost = 1000 * w * h;
    else if (type == "forest") 
        cost = 3000 * w * h;
    else if (type == "aquarium") 
        cost = 10000 * w * h;

    if (money_ < cost) {
        std::cout << "[ERROR] There is not enough money!\n";
        return;
    }

    if (col + w > width_ || row + h > height_) {
        std::cout << "[ERROR] Enclosure does not fit!\n";
        return;
    }

    for (int i = row; i < row + h; ++i) {
        for (int j = col; j < col + w; ++j) {
            if (enclosures_[i][j]) {
                std::cout << "[ERROR] Enclosure does not fit!\n";
                return;
            }
        }
    }

    Enclosure* e = nullptr;
    if (type == "savanna") e = new Savanna(col, row, w, h);
    else if (type == "forest") e = new Forest(col, row, w, h);
    else if (type == "aquarium") e = new Aquarium(col, row, w, h);

    for (int i = row; i < row + h; ++i) {
        for (int j = col; j < col + w; ++j) {
            enclosures_[i][j] = e;
        }
    }

    money_ -= cost;

    if(Zoo::isMapActive())
        printMap();
}



void Zoo::commandBuy(const Command& command) {
    const auto& p = command.getParameters();
    if (p.size() != 3) {
        std::cout << "[ERROR] Wrong number of parameters for this command!\n";
        return;
    }

    std::string name = p[0];
    int col, row;
    bool isValidCol = Utils::decimalStringToInt(p[1], col);
    bool isValidRow = Utils::decimalStringToInt(p[2], row);

    Animal* a = shop_.getAnimal(name);
    if (!a) {
        std::cout << "[ERROR] No animal with given name in the shop!\n";
        return;
    }

    if (!isValidCol || !isValidRow) {
        std::cout << "[ERROR] Invalid field position!\n";
        return;
    }

    col--; row--;

    if (col < 0 || col >= width_ || row < 0 || row >= height_) {
        std::cout << "[ERROR] Invalid field position!\n";
        return;
    }

    if (money_ < a->getPrice()) {
        std::cout << "[ERROR] There is not enough money!\n";
        return;
    }

    Enclosure* e = enclosures_[row][col];
    if (!e) {
        std::cout << "[ERROR] Field is not part of an enclosure!\n";
        return;
    }

    if (!e->hasRoom()) {
        std::cout << "[ERROR] There is not enough space in this enclosure!\n";
        return;
    }

    if (!e->isAnimalAllowed(a->getType())) {
        std::cout << "[ERROR] This animal is not allowed here!\n";
        return;
    }

    money_ -= a->getPrice();
    e->addAnimal(a);
    shop_.buy(a);
    if(Zoo::isMapActive())
        printMap();
}

void Zoo::commandRate(const Command& command) {
    if (!command.getParameters().empty()) {
        std::cout << "[ERROR] Wrong number of parameters for this command!\n";
        return;
    }

    std::vector<Enclosure*> counted;
    int total = 0;

    std::cout << "Individual ratings of enclosures:\n";

    for (int r = 0; r < height_; ++r) {
        for (int c = 0; c < width_; ++c) {
            Enclosure* current = enclosures_[r][c];
            if (!current) continue;

            bool seen = false;
            for (Enclosure* u : counted) {
                if (u == current) { 
                    seen = true; 
                    break; 
                }
            }
            if (seen) continue;

            counted.push_back(current);
            int score = current->calculateRating(*this);
            total += score;
            std::cout << "- " << current->getDisplayString() << " (" << current->getBaseColumn() + 1 
                        << "/" << current->getBaseRow() + 1 << "): " << score << "\n";
        }
    }

    std::cout << "Your zoo has an overall rating of " << total << "!\n";
    if(Zoo::isMapActive())
        printMap();
}

int Zoo::countNeighborForests(int base_row, int base_col, int width, int height) const {
    std::vector<Enclosure*> neighbor_forests;

    for (int row = base_row - 1; row <= base_row + height; ++row) {
        for (int col = base_col - 1; col <= base_col + width; ++col) {
            if (row >= 0 && row < height_ && col >= 0 && col < width_) {
                if (row >= base_row && row < base_row + height &&
                    col >= base_col && col < base_col + width) {
                    continue;
                }

                Enclosure* e = enclosures_[row][col];
                if (e && e->getType() == EnclosureType::Forest) {
                    bool already_added = false;
                    for (size_t i = 0; i < neighbor_forests.size(); ++i) {
                        if (neighbor_forests[i] == e) {
                            already_added = true;
                            break;
                        }
                    }

                    if (!already_added) {
                        neighbor_forests.push_back(e);
                    }
                }
            }
        }
    }
    return neighbor_forests.size();
}


