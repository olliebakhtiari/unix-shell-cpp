#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>

enum class Action {
  echo,
  exit,
  type,
  not_found
};

struct Command {
  Action action;
  std::string cmd_name;
  bool is_builtin;
};

const std::unordered_map<std::string, Command> COMMAND_LOOKUP = {
  {"echo", Command{Action::echo, "echo", true}},
  {"exit", Command{Action::exit, "exit", true}},
  {"type", Command{Action::type, "type", true}}
};

struct ParsedInput {
  Command cmd;
  std::vector<std::string> args;
};

ParsedInput read_input(const std::string& input) {
  std::stringstream ss(input);
  std::string token;
  std::vector<std::string> tokens;

  while (ss >> token) tokens.emplace_back(token);
  if (tokens.empty()) return {Command{Action::not_found, "", false}, {}};

  std::string command = tokens.front();
  std::vector<std::string> args(tokens.begin() + 1, tokens.end());

  return {
    COMMAND_LOOKUP.contains(command) ? COMMAND_LOOKUP.at(command) : Command{Action::not_found, command, false},
    args
  };
}

void evaluate(const ParsedInput& input) {
  switch (input.cmd.action) {
    case Action::echo: {
      if (input.args.empty()) {
	std::cout << "\n";
      } else {
        for (std::size_t i = 0; i < input.args.size(); ++i) {
          std::cout << input.args[i] + (i == input.args.size() -1 ? "\n" : " "); 
        }
      }
      break;
    }

    case Action::type: {
      if (input.args.empty()) {
	std::cout << "no command provided\n";
      } else {
        Command cmd = COMMAND_LOOKUP.contains(input.args.front()) 
	  ? COMMAND_LOOKUP.at(input.args.front())
	  : Command{Action::not_found, "", false};

	std::cout << input.args.front();
	if (cmd.action == Action::not_found) {
	  std::cout << ": not found\n";
	} else {
	  std::cout << " is " << (cmd.is_builtin ? "" : "NOT ") << "a shell builtin\n";
	}
      }
      break;
    }

    default: 
	break;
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

    if (parsed_input.cmd.action == Action::exit) return 0;
    if (parsed_input.cmd.action == Action::not_found) {
      std::cout << parsed_input.cmd.cmd_name << ": command not found\n";
    } else {
      evaluate(parsed_input);
    }
  }

  return 0;
}
