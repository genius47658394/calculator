//
// Created by kucer on 19.02.2026.
//

#pragma once
#include <cstdint>
#include <variant>

namespace Token {
    struct Integer {
        int64_t value;
    };

    struct Sign {
        char sign;
    };

    struct LPar {
        char lpar = '(';
    };

    struct RPar {
        char rpar = ')';
    };

    using Tokens = std::variant<Integer, Sign, LPar, RPar>;
}
