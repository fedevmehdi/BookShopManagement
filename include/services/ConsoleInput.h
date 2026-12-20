#pragma once

#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../validation/Date.h"

using namespace std;

class ConsoleInput {
private:
    istream& input;

    string readLine(string prompt) {
        cout << prompt << ": " << flush;
        string line;
        if (!getline(input, line)) {
            if (input.eof()) {
                throw EndOfInput{};
            }
            throw runtime_error("Could not read console input.");
        }
        const char* whitespace = " \t\r\n\f\v";
        const auto first = line.find_first_not_of(whitespace);
        if (first == string::npos) {
            return "";
        }
        const auto last = line.find_last_not_of(whitespace);
        return line.substr(first, last - first + 1);
    }

public:
    struct EndOfInput {};

    explicit ConsoleInput(istream& input) : input(input) {}

    int integer(string prompt, int minimum = 1,
                int maximum = numeric_limits<int>::max()) {
        while (true) {
            istringstream line(readLine(prompt));
            int value;
            // Reaching the end of the trimmed line rejects extra text such as 12abc.
            if ((line >> value) && line.eof() && value >= minimum && value <= maximum) {
                return value;
            }
            cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
        }
    }

    double price(string prompt) {
        while (true) {
            istringstream line(readLine(prompt));
            double value;
            if ((line >> value) && line.eof() && value >= 0 && value <= numeric_limits<double>::max()) {
                return value;
            }
            cout << "Enter a non-negative price.\n";
        }
    }

    string text(string prompt) {
        while (true) {
            const string value = readLine(prompt);
            if (!value.empty() && value.find(',') == string::npos) {
                return value;
            }
            cout << "Enter text without commas.\n";
        }
    }

    string date(string prompt) {
        while (true) {
            const string value = readLine(prompt);
            if (hasDateFormat(value)) {
                return value;
            }
            cout << "Enter a valid date in YYYY-MM-DD format.\n";
        }
    }
};
