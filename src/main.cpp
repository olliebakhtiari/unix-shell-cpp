#include <iostream>
#include <string>

enum class Command {
  exit,
  not_found
};

Command get_command(std::string& command) {
  if (command == "exit") return Command::exit;
  return Command::not_found;
}

void evaluate(Command command) {
  switch (command) {
    default: break;
  }
}

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  std::string command;

  while (1) {
    std::cout << "$ ";
    
    std::getline(std::cin, command);
    Command cmd = get_command(command);

    if (cmd == Command::exit) return 0;
    if (cmd == Command::not_found) {
      std::cout << command << ": command not found\n";
    } else {
      evaluate(cmd);
    }
  }

  return 0;
}
