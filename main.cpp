#include <iostream>

namespace {
// نفحص الحروف الإنجليزية والأرقام المسموح بها في العنوان.
bool isAsciiAlphanumeric(char c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

// نفحص الجزء قبل علامة @ ونترك المؤشر عند الفاصل إذا كان صحيحاً.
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

// نفحص مقاطع النطاق ونشترط وجود نقطة تفصل بين مقطعين.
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

// نرفض المؤشر الفارغ ثم نفحص جزأي العنوان بالترتيب.
bool isValidEmail(const char* email)
{
    return email != nullptr && isValidLocalPart(email) && isValidDomain(email + 1);
}

int main()
{
    struct TestCase {
        const char* name;
        const char* email;
        bool expected;
    };

    // كل حالة تحدد العنوان والنتيجة المتوقعة مسبقاً.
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
    int caseNumber = 0;

    // نعرض نتيجة كل حالة ونقارن صلاحية العنوان بالقيمة المتوقعة.
    for (const TestCase& test : cases) {
        const bool actual = isValidEmail(test.email);
        const bool matched = actual == test.expected;
        if (matched) {
            ++passed;
        } else {
            ++failed;
        }

        std::cout << ++caseNumber << ". " << (matched ? "PASS" : "FAIL")
                  << " | " << test.name << " | input: ";
        if (test.email == nullptr) {
            std::cout << "<null>";
        } else {
            std::cout << '"';
            for (const char* cursor = test.email; *cursor != '\0'; ++cursor) {
                if (*cursor == '\n') {
                    std::cout << "\\n";
                } else {
                    std::cout << *cursor;
                }
            }
            std::cout << '"';
        }
        std::cout << " | expected: " << (test.expected ? "valid" : "invalid")
                  << " | actual: " << (actual ? "valid" : "invalid") << '\n';
    }

    // نطبع الملخص ونعيد حالة خروج تدل على نجاح الاختبارات أو فشلها.
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
