#include <iostream>
#include "email_validator.hpp"

int main()
{
    struct TestCase {
        const char* name;
        const char* email;
        bool expected;
    };

    const TestCase cases[] = {
        {"standard address", "patient@example.com", true},
        {"plus tag and subdomain", "First.Last+tag@care.example.ly", true},
        {"digits, underscore and hyphen", "patient_2@my-clinic.ly", true},
        {"null input", nullptr, false},
        {"empty input", "", false},
        {"missing at sign", "patient.example.com", false},
        {"multiple at signs", "patient@@example.com", false},
        {"empty local part", "@example.com", false},
        {"empty domain", "patient@", false},
        {"missing domain dot", "patient@localhost", false},
        {"leading local dot", ".patient@example.com", false},
        {"trailing local dot", "patient.@example.com", false},
        {"consecutive local dots", "a..b@example.com", false},
        {"empty domain label", "patient@example..com", false},
        {"trailing domain dot", "patient@example.com.", false},
        {"leading domain dot", "patient@.example.com", false},
        {"leading domain hyphen", "patient@-example.com", false},
        {"trailing domain hyphen", "patient@example-.com", false},
        {"domain underscore", "patient@my_clinic.ly", false},
        {"space in address", "first last@example.com", false},
        {"trailing newline", "patient@example.com\n", false},
    };

    int passed = 0;
    int failed = 0;
    for (const TestCase& test : cases) {
        const bool actual = isValidEmail(test.email);
        if (actual == test.expected) {
            ++passed;
        } else {
            ++failed;
            std::cout << "FAIL " << test.name << " (expected " << std::boolalpha
                      << test.expected << ", got " << actual << ")\n";
        }
    }

    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
