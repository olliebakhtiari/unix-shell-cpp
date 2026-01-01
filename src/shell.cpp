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
      {"type", {Action::type, "type"}},
      {"pwd", {Action::pwd, "pwd"}},
      {"cd", {Action::cd, "cd"}}
    };

    auto it = look_up.find(cmd_name);
    if (it != look_up.end()) return it->second;

    std::string executable = search_for_executable_on_path(cmd_name);

    return Command{
      executable.empty() ? Action::not_found : Action::external_program, 
      executable.empty() ? cmd_name : executable
    };
  }

  ParsedInput read_input(const std::string& input) {
    std::string curr_token;
    std::vector<std::string> tokens;
    char curr_quote_char = '\0'; // '\0', '\'', or '\"'
    bool token_started = false;

    for (size_t i = 0; i < input.size(); ++i) {

      // handle backslash
      if (input[i] == '\\' && curr_quote_char != '\'') {
        if (i + 1 < input.size()) {
          char next = input[i + 1];
          if (curr_quote_char == '\"') {
            if (next == '$' || next == '\"' || next == '\\' || next == '\n') {
              curr_token += next;
              i++;
            } else {
              curr_token += input[i];
            }
          } else {
            curr_token += next;
            i++;
          }
          token_started = true;
          continue;
        }
      }

      // handle quotes
      if (input[i] == '\'' || input[i]== '\"') {
        if (curr_quote_char == '\0') {
          curr_quote_char = input[i];
          token_started = true;
        } else if (curr_quote_char == input[i]) {
          curr_quote_char = '\0';
          token_started = true;
        } else {
          curr_token += input[i];
          token_started = true;
        }

      // handle whitespace
      } else if (std::isspace(static_cast<unsigned char>(input[i])) && curr_quote_char == '\0') {
        if (token_started) {
          tokens.emplace_back(curr_token);
          curr_token.clear();
          token_started = false;
        }

      // handle all other characters
      } else {
        curr_token += input[i];
        token_started = true;
      }
    }
    if (token_started) tokens.emplace_back(curr_token);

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
    Command c = get_command(cmd);
    
    if (c.action == Action::not_found) std::cout << cmd << ": not found\n";
    else if (c.action == Action::external_program) std::cout << cmd << " is " << c.cmd_name << "\n";
    else std::cout << cmd << " is a shell builtin\n";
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

  void exec_pwd() {
    std::cout << std::filesystem::current_path().string() << "\n";
  }
  
  void exec_cd(const std::vector<std::string>& args) {
    if (args.empty()) return exec_cd({"~"});
    if (args.front().empty()) return;

    std::string path_given = args.front();
    std::filesystem::path target_path;

    if (path_given.front() == '~') {
      const char* home = std::getenv("HOME");
      if (!home) return;
      target_path = std::filesystem::path(home) 
        / path_given.substr(1 + static_cast<int>(path_given.size() > 1 && path_given[1] == '/'));
    } else if (path_given.front() == '/') {
      target_path = std::filesystem::path(path_given);
    } else {
      target_path = std::filesystem::current_path() / path_given;
    }

    std::error_code ec;
    std::filesystem::path clean_path = std::filesystem::weakly_canonical(target_path, ec);

    if (!ec && std::filesystem::exists(clean_path) && std::filesystem::is_directory(clean_path)) {
      std::filesystem::current_path(clean_path, ec);

      if (ec) {
        std::cout << "cd: " << path_given << ": Permission denied\n";
      }
    } else {
      std::cout << "cd: " << path_given << ": No such file or directory\n";
    }
  }
} // namespace Shell
