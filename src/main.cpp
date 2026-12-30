#include <iostream>
#include "parser.h"

int main() {
    try {
        Parser parser(std::cin);
        Tokens tokens = parser.parse();

        for (const auto& token : tokens) {
            std::cout << "[" << token->get_line() << " : " << token->get_column() << "]" << std::endl;
            std::cout << (token->get_kind() == TokenKind::Number ? "Number: " : "Word: ");
            token->print(std::cout);
            std::cout << std::endl;
        }
    } catch (const ParseError& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}

// Get-Content examples/test1.fs -Raw | ./bin/interpretator.exe
