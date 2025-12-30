#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <cstdlib>
#include <filesystem>

enum class Action {
  echo,
  exit,
  type,
  not_found
};

struct Command {
  Action action;
  std::string cmd_name;
};

Command get_command(const std::string& cmd_name) {
    static const std::unordered_map<std::string_view, Command> look_up = {
        {"echo", {Action::echo, "echo"}},
        {"exit", {Action::exit, "exit"}},
        {"type", {Action::type, "type"}}
    };
    
    auto it = look_up.find(cmd_name);
    if (it != look_up.end()) return it->second;
    
    return Command{Action::not_found, cmd_name};
}

struct ParsedInput {
  Command cmd;
  std::vector<std::string> args;
};

ParsedInput read_input(std::string input) {
  std::stringstream ss(std::move(input));
  std::string token;
  std::vector<std::string> tokens;

  while (ss >> token) tokens.emplace_back(token);
  if (tokens.empty()) return {Command{Action::not_found, ""}, {}};

  std::string command = tokens.front();
  std::vector<std::string> args(tokens.begin() + 1, tokens.end());

  return {get_command(command), args};
}

bool is_executable(const std::filesystem::path& p) {
    std::error_code ec;
    auto status = std::filesystem::status(p, ec);

    if (ec) return false;

    if (!std::filesystem::exists(status) || !std::filesystem::is_regular_file(status)) {
        return false;
    }

    auto perms = status.permissions();
    return (perms & (std::filesystem::perms::owner_exec | 
                     std::filesystem::perms::group_exec | 
                     std::filesystem::perms::others_exec)) != std::filesystem::perms::none;
}

std::string search_in_directories_on_path(std::string_view file_name) {
    const char* env_path_var = std::getenv("PATH");
    if (!env_path_var) return "";

    std::string path_str = env_path_var;
    std::stringstream ss(path_str);
    std::string curr_dir;
    std::error_code ec;

    while (std::getline(ss, curr_dir, ':')) {
        std::filesystem::path curr_full_path = std::filesystem::path(curr_dir) / file_name; 

        if (std::filesystem::exists(curr_full_path, ec) && is_executable(curr_full_path)) {
            return curr_full_path.string();
        }
    }
    return "";
}

void evaluate(const ParsedInput& input) {
  switch (input.cmd.action) {
    case Action::echo: {
      if (input.args.empty()) {
	std::cout << "\n";
      } else {
        for (std::size_t i = 0; i < input.args.size(); ++i) {
          std::cout << input.args[i] << (i == input.args.size() -1 ? "\n" : " "); 
        }
      }
      break;
    }

    case Action::type: {
      if (input.args.empty()) {
	std::cout << "no command provided\n";
      } else {
	std::cout << input.args.front(); 
	if (get_command(input.args.front()).action != Action::not_found) {
	  std::cout << " is a shell builtin\n";
	}
	else if (std::string file_path = search_in_directories_on_path(input.args.front()); !file_path.empty()) {
	  std::cout << " is " << file_path << "\n";
	} else {
	  std::cout << ": not found\n";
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
    if (input.empty()) continue;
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
