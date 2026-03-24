#include "lexer.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

int main(int argc, char* argv[]) {
    std::cout << "syzkaller C++ Compiler - Lexer Test" << std::endl;
    std::cout << "====================================" << std::endl;
    
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <syzlang_file>" << std::endl;
        return 1;
    }
    
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Cannot open file: " << argv[1] << std::endl;
        return 1;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();
    file.close();
    
    syz::Lexer lexer(source, argv[1]);
    std::vector<syz::Token> tokens = lexer.tokenizeAll();
    
    std::cout << "\nTokens found:" << std::endl;
    std::cout << "-------------" << std::endl;
    for (const auto& token : tokens) {
        std::cout << token.toString() << std::endl;
    }
    
    if (lexer.hasErrors()) {
        std::cout << "\nErrors:" << std::endl;
        for (const auto& error : lexer.getErrors()) {
            std::cerr << error.toString() << std::endl;
        }
        return 1;
    }
    
    std::cout << "\n✓ Lexer completed successfully. Found " 
              << tokens.size() << " tokens." << std::endl;
    return 0;
}
