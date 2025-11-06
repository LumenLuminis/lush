#include <string>
#include <iostream>

int echo(std::string input){
	if (input.length()<=5){ std::cout << "" << std::endl; return 1; }
	std::cout << input.substr(5,-1) << std::endl;
	return 0;
}
