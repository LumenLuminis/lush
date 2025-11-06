#include <unistd.h>
#include <iostream>
#include <string>
#include "pwd.hpp"


/**
 * @brief return only the non-parent-prefixed path. Gets called until only a relative path "downwards" remains
 *
 * @param path stripped relative path
 */
std::string climb_parents(std::string path) {
    if (path.substr(0,3)=="../" and path.length()>=4) {
        return path.substr(3);
    }
    else {
        return "";
    }
}

/**
 * @brief Implements cd functionality with different modes
 *
 * @param path path to change to
 */
int cd(std::string path) {
    int exit_code = 127;
    if (path[0]=='/') { // ABSOLUTE
        exit_code = chdir(path.c_str());
    }
    else if (path[0]=='~') { // HOME
        std::string homedir = getenv("HOME");
        exit_code =	chdir((homedir+path.substr(1)).c_str());
    }
    else { // RELATIVE
        if (path.substr(0,2)=="..") { // Relative, upwards motion
            // Initialise the "parent_dir" variable to the current directory, then "climb" it by cutting of the last folder for each "../" in our path
            std::string parent_dir = pwd();
            path = climb_parents(path);
            parent_dir = parent_dir.substr(0,parent_dir.find_last_of("/"));
            while (path.substr(0,3)=="../") {
                path = climb_parents(path);
                parent_dir = parent_dir.substr(0,parent_dir.find_last_of("/"));
            }
            exit_code = chdir((parent_dir+"/"+path).c_str());
            return exit_code;
        }
        else if (path == "" or path == " ") { // "Home" Shortcut. Technically not a relative path but has no prefix, thus needs to be a subcheck of relative
            std::string homedir = getenv("HOME");
            exit_code =	chdir((homedir).c_str());
            return exit_code;
        }
        exit_code = chdir((pwd()+"/"+path).c_str()); // If it is neither upwards, nor empty, we can guess that it is meant to be a subfolder of our cwd
    }
    if ( exit_code == -1) { // Just print an error. Technically not required to be "No such file", but for our purposes (the challenge) we can assume it is.
        std::cout << "cd: " + path + ": No such file or directory" << std::endl;
    }
    return exit_code;
}
