#include "frontend/Reader.hpp"
#include "handlers/CommandHandler.hpp"
#include <iostream>
#include <optional>

int main(){
    Reader reader{std::cin};
    LRUCache cache(10);
    CommandHandler commandHandler(cache);
    
    std::cout << "> ";
    while(auto command = reader.readCommand()){
        std::string response = commandHandler.handleCommand(command.value());
        std::cout << "|--> "<< response << "\n";
        std::cout << "> ";
    }
    return 0;
}