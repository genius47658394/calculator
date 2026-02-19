//
// Created by kucer on 19.02.2026.
//

#include "Evaluator.h"
#include "Token.h"

using namespace Token;

#include <algorithm>
#include <iostream>


Evaluator::Evaluator(std::vector<Tokens> tokens)
    : tokens(std::move(tokens)), current_pos(0) {}

int64_t Evaluator::_parse_expression() {
    int64_t result = 0;
    char last_op = '+';

    while (current_pos < tokens.size()) {
        auto& token = tokens[current_pos];

        if (std::holds_alternative<Integer>(token)) {
            int64_t value = std::get<Integer>(token).value;
            result = _apply_operation(result, value, last_op);
            current_pos++;
        }
        else if (std::holds_alternative<Sign>(token)) {
            last_op = std::get<Sign>(token).sign;
            current_pos++;
        }
        else if (std::holds_alternative<LPar>(token)) {
            current_pos++;
            int64_t inner_result = _parse_expression();
            result = _apply_operation(result, inner_result, last_op);
        }
        else if (std::holds_alternative<RPar>(token)) {
            current_pos++;
            return result;
        }
    }

    return result;
}

int64_t Evaluator::_apply_operation(int64_t a, int64_t b, char op) {
    switch(op) {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            if (b == 0)
                std::cerr << "Division on zero";
            return a / b;
        default:
            return b;
    }
}

int64_t Evaluator::evaluate() {
    current_pos = 0;
    return _parse_expression();
}
