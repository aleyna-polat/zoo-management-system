#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <string>
#include <vector>

enum class CommandType {
    SHOP,
    INFO,
    MAP,
    BUILD,
    BUY,
    QUIT,
    RATE,
    INVALID,
    WRONG_PARAM
};

class Command{
  private:
    CommandType type_;
    std::vector<std::string> parameters_;
  
  public:
    Command(std::vector<std::string>& input);
    Command(CommandType type) : type_(type) {}
    ~Command(){}
    Command(const Command& c) = default;

    bool isQuit();
    CommandType getType();
    const std::vector<std::string>& getParameters() const;
    void setType(CommandType type);

};

#endif