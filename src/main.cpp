// "Copyright 2025, LumenLuminis
#include "cd.hpp"
#include "echo.hpp"
#include "find_command.hpp"
#include "pwd.hpp"
#include <cstdlib>
#include <filesystem>
#include <iostream>
// TODO add support for ;, add support for local cwd binaries; add support for ENV Vars

std::string builtins[5] = {"exit", "echo", "type", "pwd", "cd"};


/**
 * @brief exits the shell, providing exit code (arg). (Since this is still wrapped in in catch_exit 0 will continue as usual. This behaviour might be relevant for scripting etc, which is currently Out Of Scope)
 */
int exit(std::string command) {
    int e_code = stoi(command.substr(5));
    return e_code;
}

void command_not_found(std::string command) {
    std::cout << command << ": not found" << std::endl;
}

/**
 * @brief adjusts the PATH variable to include the current path, then passes to the relevant module
 *
 * @param command "" if not found, the binary absolute path otherwise. Prints "not found" by itself.
 */
std::string find_command(std::string command) {
    std::string path = std::getenv("PATH");
    path = std::filesystem::current_path().string() + ":" + path;
    std::string exepath = find_command_in_path(path, command);

    if (exepath == "") {
        command_not_found(command);
        return exepath;
    } else {
        return exepath;
    }
}

int type(std::string command) {
    std::string argument = command.substr(5); // since we know "type " is always 5 chars, treat everything else as arg

    for (std::string builtinfun : builtins) { // case command is builtin
        if (argument == builtinfun) {
            std::cout << argument << " is a shell builtin" << std::endl;
            return 0;
        }
    }

    // case command is not in builtins -> search in path. Not found is handled by search
    std::string exepath = find_command(argument);
    if (exepath != "") {
        std::cout << argument + " is " + exepath << std::endl;
        return 0;
    } else {
        return 1;
    }
}

/**
 * @brief splits the command at the first space into a 2-vector of strings. Returns the command with the arguments as a string
 *
 * @param path command string
 * @return vector<command, args>
 */
std::vector<std::string> split_command_arg(std::string path) {
    std::vector<std::string> v;

    int start, end;
    start = end = 0;

    char dl = ' ';
    end = path.find(dl);
    if (end == std::string::npos) {
        v.push_back(path);
        v.push_back(""); // since we can't find an argument i decided to just push an empty string
        return v;
    }
    v.push_back(path.substr(start, end));
    if (path.length() > end) {
        v.push_back(path.substr(end + 1, path.length()));
    }

    return v;
}

/**
 * @brief splits the command at all spaces into a vector of all words. -> command, arg1, arg2, ...
 *
 * @param path command string
 * @return vector<command, arg1, arg2, ...>
 */
std::vector<std::string> split_command_args(std::string path) {
    std::vector<std::string> v;

    int start, end;
    start = end = 0;

    char dl = ' ';
    while ((start = path.find_first_not_of(dl, end)) != std::string::npos) {
        end = path.find(dl, start);
        v.push_back(path.substr(start, end - start));
    }
    return v;
}

/**
 * @brief The main parser function. First gets the command without the arguments, compares against the builtins, then tries to call local or path binaries
 *
 * @param command command string
 * @return Exit Codes, 127 -> Error, 256 -> Found, continue with REPL
 */
int parser(std::string command) {
    // Since we want a REPL i am using exit code 256 as a "continue" statement, even though the correct exit code for the functions being executed is 0 as successful.
    std::string substr = split_command_arg(command)[0];
    if (substr == builtins[0]) { 					// the builtins are in their respective source files excluding cd as that was too short to justify an entire file.
        return exit(command);							// EXIT
    } else if (substr == builtins[1]) {		// ECHO
        /*return*/ echo(command);
        return 256;
    } else if (substr == builtins[2]) {		// TYPE
        /*return*/ type(command);
        return 256;
    } else if (command == builtins[3]) {	// PWD
        std::cout << pwd() << "\n";
        return 256;
    } else if (substr == builtins[4]) {		// CD
        std::vector<std::string> v = split_command_arg(command);
        std::string path = v[1];
        cd(path);
        return 256;
    } else {
        char ch = command[0];
        if (ch == '_') { //
            std::system(find_command(command.substr(1)).c_str());
        }
        if (find_command(split_command_args(command)[0]) == "") {
            return 1;
        } else { // try calling the command directly
            std::system(command.c_str());
        }
        return 127;
    }
}

/**
 * @brief print Prompt. If we would do theming, this should be customizable.
 */
void printsetup() {
    // Codecrafters starting block
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::cout << "$ ";
}

/**
 * @brief Read-evaluate-print-loop. In this case, print the prefix / prompt, then get input. Any Parsing is done in parser()
 */
int repl() {
    printsetup();
    std::string input;
    std::getline(std::cin, input);
    return parser(input);
}

/**
 * @brief wraps our repl so we don't exit on 0
 */
int catch_exit() {
    int e_code = repl();
    if (e_code == 0) {
        return 0;
    } else {
        catch_exit();
    }
    return 256;
}

int main() {
    return catch_exit();
}
