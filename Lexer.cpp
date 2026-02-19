//
// Created by kucer on 19.02.2026.
//

#include "Lexer.h"

#include <stdexcept>

Lexer::Lexer(std::string code) : code(std::move(code)) {}

std::string Lexer::_get_int_word(std::string::iterator it) {
    std::string int_word{};

    while (std::isdigit(*it)) {
        int_word.push_back(*it);
        ++it;
    }

    return int_word;
}

bool Lexer::_is_sign(std::string::iterator it) {
    return *it == '+' || *it == '-' || *it == '*' || *it == '/';
}

std::vector<Token::Tokens> Lexer::tokenize() {
    std::vector<Token::Tokens> tokens{};

    for (auto it = code.begin(); it != code.end(); ++it) {
        if (std::isdigit(*it)) {
            tokens.push_back(Token::Integer{std::stoi(_get_int_word(it))});
            continue;
        }

        if (_is_sign(it)) {
            tokens.push_back(Token::Sign{*it});
            continue;
        }

        if (*it == '(') {
            tokens.push_back(Token::LPar{});
            continue;
        }

        if (*it == ')') {
            tokens.push_back(Token::RPar{});
            continue;
        }

        if (*it == ' ') continue;

        throw std::logic_error(std::string("Unexpected token: ").append(&*it));
    }

    return tokens;
}

