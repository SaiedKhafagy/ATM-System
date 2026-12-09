#pragma once
#include <string>
#include <cctype>
#include <ctime>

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

inline std::string getCurrentDateTime() {
    std::time_t now = std::time(nullptr);
    std::tm localTime;
    localtime_s(&localTime, &now);

    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%d/%m/%Y %H:%M", &localTime);
    return std::string(buffer);
}
