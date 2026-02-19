//
// Created by kucer on 19.02.2026.
//

#pragma once
#include <vector>

#include "Token.h"

class Evaluator {
private:
    std::vector<Token::Tokens> tokens;
    size_t current_pos;

    int64_t _parse_expression();
    int64_t _apply_operation(int64_t a, int64_t b, char op);

public:
    explicit Evaluator(std::vector<Token::Tokens> tokens);
    int64_t evaluate();
};
