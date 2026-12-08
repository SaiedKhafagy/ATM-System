#pragma once
#include <string>
#include <cctype>

struct Transaction {
    std::string type;
    int amount;
    std::string date;

    Transaction(std::string t, int a, std::string d) : type(t), amount(a), date(d) {}
};

inline bool isValidPIN(const std::string& pin) {
    if (pin.length() != 4) return false;
    for (char c : pin) {
        if (!isdigit(c)) return false;
    }
    return true;
}
