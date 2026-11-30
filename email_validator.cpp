#include "email_validator.hpp"

bool isValidEmail(const char* email)
{
    if (email == nullptr) {
        return false;
    }

    int localLength = 0;
    char previous = '\0';
    while (*email != '\0' && *email != '@') {
        const char c = *email;
        const bool alphanumeric = (c >= 'a' && c <= 'z') ||
                                  (c >= 'A' && c <= 'Z') ||
                                  (c >= '0' && c <= '9');
        if (!alphanumeric && c != '_' && c != '+' && c != '-' && c != '.') {
            return false;
        }
        if (c == '.' && (localLength == 0 || previous == '.')) {
            return false;
        }
        ++localLength;
        previous = c;
        ++email;
    }
    if (*email != '@' || localLength == 0 || previous == '.') {
        return false;
    }

    ++email;
    bool hasDot = false;
    bool hasLabelCharacter = false;
    previous = '\0';
    while (*email != '\0') {
        const char c = *email;
        const bool alphanumeric = (c >= 'a' && c <= 'z') ||
                                  (c >= 'A' && c <= 'Z') ||
                                  (c >= '0' && c <= '9');
        if (c == '.') {
            if (!hasLabelCharacter || previous == '-') {
                return false;
            }
            hasDot = true;
            hasLabelCharacter = false;
        } else {
            if (!alphanumeric && !(c == '-' && hasLabelCharacter)) {
                return false;
            }
            hasLabelCharacter = true;
        }
        previous = c;
        ++email;
    }
    return hasDot && hasLabelCharacter && previous != '-';
}
