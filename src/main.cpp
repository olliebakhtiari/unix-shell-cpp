#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>

enum class Command {
  echo,
  exit,
  not_found
};

const std::unordered_map<std::string, Command> COMMAND_LOOKUP = {
  {"echo", Command::echo},
  {"exit", Command::exit},
};

struct ParsedInput {
  Command cmd;
  std::string cmd_name;
  std::vector<std::string> args;
};

ParsedInput read_input(const std::string& input) {
  std::stringstream ss(input);
  std::string token;
  std::vector<std::string> tokens;

  while (ss >> token) tokens.emplace_back(token);
  if (tokens.empty()) return {Command::not_found, {}};

  std::string command = tokens[0];
  std::vector<std::string> args(tokens.begin() + 1, tokens.end());

  return {
    COMMAND_LOOKUP.contains(command) ? COMMAND_LOOKUP.at(command) : Command::not_found,
    command,
    args
  };
}

void evaluate(const ParsedInput& input) {
  switch (input.cmd) {
    case Command::echo: {
      for (std::size_t i = 0; i < input.args.size(); ++i) {
        std::cout << input.args[i] + (i == input.args.size() -1 ? "\n" : " "); 
      }
      break;
    }
    default: break;
  }
}

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  std::string input;

  while (1) {
    std::cout << "$ ";
    
    std::getline(std::cin, input);
    ParsedInput parsed_input = read_input(input);

    if (parsed_input.cmd == Command::exit) return 0;
    if (parsed_input.cmd == Command::not_found) {
      std::cout << parsed_input.cmd_name << ": command not found\n";
    } else {
      evaluate(parsed_input);
    }
  }

  return 0;
}
