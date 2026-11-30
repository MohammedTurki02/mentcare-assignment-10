#include "email_validator.hpp"

namespace {
bool isAsciiAlphanumeric(char c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

bool isValidLocalPart(const char*& cursor)
{
    char previous = '\0';
    while (*cursor != '\0' && *cursor != '@') {
        const char c = *cursor;
        if (c == '.') {
            if (previous == '\0' || previous == '.') {
                return false;
            }
        } else if (!isAsciiAlphanumeric(c) && c != '_' && c != '+' && c != '-') {
            return false;
        }
        previous = c;
        ++cursor;
    }

    return *cursor == '@' && previous != '\0' && previous != '.';
}

bool isValidDomain(const char* cursor)
{
    bool hasDot = false;
    char previous = '\0';
    while (*cursor != '\0') {
        const char c = *cursor;
        if (c == '.') {
            if (!isAsciiAlphanumeric(previous)) {
                return false;
            }
            hasDot = true;
        } else if (!isAsciiAlphanumeric(c)) {
            if (c != '-' || previous == '\0' || previous == '.') {
                return false;
            }
        }
        previous = c;
        ++cursor;
    }

    return hasDot && isAsciiAlphanumeric(previous);
}
}

bool isValidEmail(const char* email)
{
    return email != nullptr && isValidLocalPart(email) && isValidDomain(email + 1);
}
