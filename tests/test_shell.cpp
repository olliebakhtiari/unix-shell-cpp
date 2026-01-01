#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_session.hpp>
#include <sstream>
#include <iostream>
#include <filesystem>
#include "../src/shell.hpp"

TEST_CASE("get_command returns correct command for builtins", "[get_command]") {
  auto cmd = Shell::get_command("echo");
  REQUIRE(cmd.action == Shell::Action::echo);
  REQUIRE(cmd.cmd_name == "echo");

  cmd = Shell::get_command("exit");
  REQUIRE(cmd.action == Shell::Action::exit);
  REQUIRE(cmd.cmd_name == "exit");

  cmd = Shell::get_command("type");
  REQUIRE(cmd.action == Shell::Action::type);
  REQUIRE(cmd.cmd_name == "type");

  cmd = Shell::get_command("pwd");
  REQUIRE(cmd.action == Shell::Action::pwd);
  REQUIRE(cmd.cmd_name == "pwd");

  cmd = Shell::get_command("cd");
  REQUIRE(cmd.action == Shell::Action::cd);
  REQUIRE(cmd.cmd_name == "cd");
}

TEST_CASE("get_command returns external_program for found executable", "[get_command]") {
  // Assuming 'ls' is on PATH
  auto cmd = Shell::get_command("ls");
  REQUIRE(cmd.action == Shell::Action::external_program);
  REQUIRE(!cmd.cmd_name.empty());
}

TEST_CASE("get_command returns not_found for unknown command", "[get_command]") {
  auto cmd = Shell::get_command("nonexistentcommand");
  REQUIRE(cmd.action == Shell::Action::not_found);
  REQUIRE(cmd.cmd_name == "nonexistentcommand");
}

TEST_CASE("read_input parses single command", "[read_input]") {
  auto parsed = Shell::read_input("echo hello");
  REQUIRE(parsed.cmd.action == Shell::Action::echo);
  REQUIRE(parsed.args == std::vector<std::string>{"hello"});
}

TEST_CASE("read_input parses command with multiple args", "[read_input]") {
  auto parsed = Shell::read_input("echo hello world");
  REQUIRE(parsed.cmd.action == Shell::Action::echo);
  REQUIRE(parsed.args == std::vector<std::string>{"hello", "world"});
}

TEST_CASE("read_input handles empty input", "[read_input]") {
  auto parsed = Shell::read_input("");
  REQUIRE(parsed.cmd.action == Shell::Action::not_found);
  REQUIRE(parsed.args.empty());
}

TEST_CASE("exec_echo outputs correctly", "[exec_echo]") {
  std::stringstream ss;
  auto old_cout = std::cout.rdbuf(ss.rdbuf());

  Shell::exec_echo({"hello", "world"});
  std::cout.rdbuf(old_cout);

  REQUIRE(ss.str() == "hello world\n");
}

TEST_CASE("exec_echo with no args", "[exec_echo]") {
  std::stringstream ss;
  auto old_cout = std::cout.rdbuf(ss.rdbuf());

  Shell::exec_echo({});
  std::cout.rdbuf(old_cout);

  REQUIRE(ss.str() == "\n");
}

TEST_CASE("exec_type for builtin", "[exec_type]") {
  std::stringstream ss;
  auto old_cout = std::cout.rdbuf(ss.rdbuf());

  Shell::exec_type({"echo"});
  std::cout.rdbuf(old_cout);

  REQUIRE(ss.str() == "echo is a shell builtin\n");
}

TEST_CASE("exec_type for external", "[exec_type]") {
  std::stringstream ss;
  auto old_cout = std::cout.rdbuf(ss.rdbuf());

  Shell::exec_type({"ls"});
  std::cout.rdbuf(old_cout);

  REQUIRE(ss.str().find("ls is ") != std::string::npos);
}

TEST_CASE("exec_type for not found", "[exec_type]") {
  std::stringstream ss;
  auto old_cout = std::cout.rdbuf(ss.rdbuf());

  Shell::exec_type({"nonexistent"});
  std::cout.rdbuf(old_cout);

  REQUIRE(ss.str() == "nonexistent: not found\n");
}

TEST_CASE("exec_pwd outputs current path", "[exec_pwd]") {
  std::stringstream ss;
  auto old_cout = std::cout.rdbuf(ss.rdbuf());

  Shell::exec_pwd();
  std::cout.rdbuf(old_cout);

  REQUIRE(!ss.str().empty());
  REQUIRE(ss.str().back() == '\n');
}

TEST_CASE("exec_cd changes directory with relative path", "[exec_cd]") {
  namespace fs = std::filesystem;
  std::filesystem::path original_path = std::filesystem::current_path();

  std::filesystem::path test_dir = original_path / "test_dir_tmp";
  std::filesystem::create_directory(test_dir);

  Shell::exec_cd({"test_dir_tmp"});

  REQUIRE(std::filesystem::current_path() == test_dir);

  Shell::exec_cd({".."});
  REQUIRE(std::filesystem::current_path() == original_path);

  std::filesystem::remove(test_dir);
}

TEST_CASE("exec_cd handles absolute paths", "[exec_cd]") {
  namespace fs = std::filesystem;
  std::filesystem::path original_path = std::filesystem::current_path();

  std::string target = "/usr"; 
  if (!std::filesystem::exists(target)) target = "/"; 

  Shell::exec_cd({target});

  REQUIRE(std::filesystem::current_path().string() == target);

  std::filesystem::current_path(original_path);
}

TEST_CASE("exec_cd prints error for non-existent directory", "[exec_cd]") {
  std::stringstream ss;
  auto old_cout = std::cout.rdbuf(ss.rdbuf());

  Shell::exec_cd({"this_directory_does_not_exist_12345"});

  std::cout.rdbuf(old_cout);

  REQUIRE(ss.str() == "cd: this_directory_does_not_exist_12345: No such file or directory\n");
}

int main(int argc, char* argv[]) {
  return Catch::Session().run(argc, argv);
}
