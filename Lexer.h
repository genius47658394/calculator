//
// Created by kucer on 19.02.2026.
//

#pragma once
#include <string>
#include <vector>

#include "Token.h"

class Lexer {
private:
    std::string code;
    std::string _get_int_word(std::string::iterator it);
    [[nodiscard]] bool _is_sign(std::string::iterator it);
public:
    explicit Lexer(std::string code);
    std::vector<Token::Tokens> tokenize();
};
