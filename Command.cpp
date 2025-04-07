#include "Command.hpp"

CommandType stringToCommandType(const std::string& str){
  if (str == "shop") return CommandType::SHOP;
  if (str == "info") return CommandType::INFO;
  if (str == "map") return CommandType::MAP;
  if (str == "build") return CommandType::BUILD;
  if (str == "buy") return CommandType::BUY;
  if (str == "quit") return CommandType::QUIT;
  if (str == "rate") return CommandType::RATE;
  return CommandType::INVALID;
}

Command::Command(std::vector<std::string>& input){
  if (input.empty()) {
      type_ = CommandType::WRONG_PARAM;
      return;
  }
  
  type_ = stringToCommandType(input.at(0));

  for(size_t i = 1; i < input.size(); i++){
    parameters_.push_back(input.at(i));
  }
}

bool Command::isQuit(){
  return type_ == CommandType::QUIT;
}

CommandType Command::getType(){
  return type_;
}

const std::vector<std::string>& Command::getParameters() const{
  return parameters_;
}

void Command::setType(CommandType type){
  type_ = type;
}
