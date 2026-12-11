#include<fstream>
#include<iostream>
#include "json.hpp"


using nlohmann::json;


int main(int argc, char const *argv[]) {
    std::ifstream readf("example.txt");
    json data = json::parse(readf);
    std::string hello = data.at("Hello");
    std::cout << hello;

    
    return 0;
}
