#include "shell.hpp"
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>

namespace Shell {

  Command get_command(const std::string& cmd_name) {
    static const std::unordered_map<std::string_view, Command> look_up = {
      {"echo", {Action::echo, "echo"}},
      {"exit", {Action::exit, "exit"}},
      {"type", {Action::type, "type"}}
    };

    auto it = look_up.find(cmd_name);
    if (it != look_up.end()) return it->second;

    std::string executable = search_for_executable_on_path(cmd_name);

    return Command{
      executable.empty() ? Action::not_found : Action::external_program, 
      executable.empty() ? cmd_name : executable
    };
  }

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

  std::string search_for_executable_on_path(const std::string& file_name) {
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

  void exec_echo(const std::vector<std::string>& args) {
    if (args.empty()) {
      std::cout << "\n";
    } else {
      for (std::size_t i = 0; i < args.size(); ++i) {
        std::cout << args[i] << (i == args.size() -1 ? "\n" : " "); 
      }
    }
  }

  void exec_type(const std::vector<std::string>& args) {
    if (args.empty()) return;

    std::string cmd = args.front();
    Action a = get_command(cmd).action;

    if (a == Action::echo || a == Action::exit || a == Action::type) {
      std::cout << cmd << " is a shell builtin\n";
    } else {
      std::string executable = search_for_executable_on_path(cmd);
      if (!executable.empty()) {
        std::cout << cmd << " is " << executable << "\n";
      } else {
        std::cout << cmd << ": not found\n";
      }
    }
  }

void exec_external_program(const std::string& executable, const std::vector<std::string>& args) {
    pid_t pid = fork();

    if (pid == 0) {
        std::filesystem::path p(executable);
        std::string cmd_name = p.filename().string();

        std::vector<char*> c_args;
        c_args.push_back(const_cast<char*>(cmd_name.c_str())); 
        for (auto& a : args) c_args.push_back(const_cast<char*>(a.c_str()));
        c_args.push_back(nullptr);

        execv(executable.c_str(), c_args.data());

        _exit(1);
    } else if (pid > 0) {
        int status;
        waitpid(pid, &status, 0);
    }
}

} // namespace Shell
