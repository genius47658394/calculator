#include <iostream>

#include "Evaluator.h"
#include "Lexer.h"

int main() {
    std::string expression;

    std::cout << "Enter expression: ";

    std::getline(std::cin, expression);

    std::cout << '\n';

    Lexer lexer{expression};

    auto tokens = lexer.tokenize();

    auto print_tokens = [&] {
        for (auto token: tokens) {
            std::visit([](auto value) {
                using T = std::decay_t<decltype(value)>;

                if constexpr (std::is_same_v<T, Token::Integer>)
                    std::cout << "Integer: " << value.value << '\n';

                if constexpr (std::is_same_v<T, Token::Sign>)
                    std::cout << "Sign: " << value.sign << '\n';

                if constexpr (std::is_same_v<T, Token::LPar>)
                    std::cout << "Left Parentheses: " << "(\n";

                if constexpr (std::is_same_v<T, Token::RPar>)
                    std::cout << "Right Parentheses: " << ")\n";
            }, token);
        }
    };

    print_tokens();

    std::cout << '\n';

    Evaluator evaluator{tokens};

    int64_t result = evaluator.evaluate();

    std::cout << "Result: " << result;
    return 0;
}
