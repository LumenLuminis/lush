#include <filesystem>
#include <string>

// Literally just return the current working directory. 
std::string pwd() {
		return std::filesystem::current_path().string();
}
