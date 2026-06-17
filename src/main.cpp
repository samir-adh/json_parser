#include <fstream>
#include <iostream>
#include <string>
#include "json_parser.h"

std::string base_dir = "/media/samir/storage/lab/json_parser/";

int main(int argc, char **argv) {
	std::fstream file {base_dir + "examples/json_array_with_objects.json"};
	std::string content {};
	std::string line {};
	while (std::getline(file, line)) {
		content += line + '\n';
	}
	JsonParser::JsonParser json_parser {content};
    std::cout << content << std::endl;
    return 0;
}
