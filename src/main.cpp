#include "shell.hpp"
#include <iostream>
#include <csignal>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  signal(SIGINT, SIG_IGN);

  std::string input;

  while (1) {
    std::cout << "$ ";
    
    std::getline(std::cin, input);
    if (input.empty()) continue;
    Shell::ParsedInput parsed_input = Shell::read_input(input);

    if (parsed_input.cmd.action == Shell::Action::exit) return 0;

    switch (parsed_input.cmd.action) {
      case Shell::Action::not_found: {
        std::cerr << parsed_input.cmd.cmd_name << ": command not found\n";
        break;
      }

      case Shell::Action::echo: {
        Shell::Redirector out_guard(parsed_input.stdout_path);
        Shell::Redirector err_guard(parsed_input.stderr_path, STDERR_FILENO);
        Shell::exec_echo(parsed_input.args);
        break;
      }

      case Shell::Action::type: {
        Shell::Redirector out_guard(parsed_input.stdout_path);
        Shell::Redirector err_guard(parsed_input.stderr_path, STDERR_FILENO);
        Shell::exec_type(parsed_input.args);
        break;
      }

      case Shell::Action::external_program: {
        Shell::exec_external_program(
          parsed_input.cmd.cmd_name,
          parsed_input.args,
          parsed_input.stdout_path,
          parsed_input.stderr_path
        );
        break;
      }

      case Shell::Action::pwd: {
        Shell::Redirector out_guard(parsed_input.stdout_path);
        Shell::Redirector err_guard(parsed_input.stderr_path, STDERR_FILENO);
        Shell::exec_pwd();
        break;
      }
      
      case Shell::Action::cd: {
        Shell::exec_cd(parsed_input.args);
        break;
      }

      default: 
        std::cout << "command not implemented\n";
        break;
    }
  }

  return 0;
}
