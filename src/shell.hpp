#pragma once

#include <string>
#include<vector>
#include<filesystem>

namespace Shell {

  enum class Action {
    echo,
    exit,
    type,
    external_program,
    pwd,
    cd,
    not_found
  };

  struct Command {
    Action action;
    std::string cmd_name;
  };

  struct ParsedInput {
    Command cmd;
    std::vector<std::string> args;
    std::string redirect_stdout_path="";
  };

  class Redirector {
    int old_stdout;
    int file_fd;

    public:
      Redirector(const std::string& path);
      ~Redirector();
  };

  ParsedInput read_input(const std::string& input);
  std::vector<std::string> parse_tokens(const std::string& input);
  Command get_command(const std::string& cmd_name);

  std::string search_for_executable_on_path(const std::string& file_name);
  bool is_executable(const std::filesystem::path& p);

  void exec_type(const std::vector<std::string>& args);
  void exec_echo(const std::vector<std::string>& args);
  void exec_external_program(
    const std::string& executable,
    const std::vector<std::string>& args,
    const std::string& redirect_stdout_path
  );
  void exec_pwd();
  void exec_cd(const std::vector<std::string>& args);

}; // namespace Shell
