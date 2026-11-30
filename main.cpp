#include <iostream>

// نستخدم هذه الدالة لمعرفة هل المحرف حرف إنجليزي أو رقم.
bool isLetterOrDigit(char c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

bool isValidEmail(const char email[])
{
    // nullptr يعني أن الدالة لم تستلم عنواناً.
    if (email == nullptr) {
        return false;
    }

    int i = 0;

    // نفحص المحارف قبل @. المحرف '\0' يدل على نهاية النص.
    while (email[i] != '@' && email[i] != '\0') {
        char c = email[i];
        if (c == '.') {
            // نرفض النقطة في البداية أو بعد نقطة أخرى.
            if (i == 0 || email[i - 1] == '.') {
                return false;
            }
        } else if (!isLetterOrDigit(c) && c != '_' && c != '+' && c != '-') {
            return false;
        }
        i++;
    }

    // نحتاج إلى @ وجزء غير فارغ قبلها لا ينتهي بنقطة.
    if (i == 0 || email[i] != '@' || email[i - 1] == '.') {
        return false;
    }

    i++;
    int domainStart = i;
    bool hasDot = false;

    // نفحص النطاق. كل مقطع يبدأ وينتهي بحرف أو رقم.
    while (email[i] != '\0') {
        char c = email[i];
        if (c == '.') {
            if (!isLetterOrDigit(email[i - 1])) {
                return false;
            }
            hasDot = true;
        } else if (c == '-') {
            if (i == domainStart || email[i - 1] == '.') {
                return false;
            }
        } else if (!isLetterOrDigit(c)) {
            return false;
        }
        i++;
    }

    // النطاق يحتوي على نقطة واحدة على الأقل وينتهي بحرف أو رقم.
    return hasDot && isLetterOrDigit(email[i - 1]);
}

// نشغّل حالة واحدة. نعيد 0 إذا نجحت و1 إذا فشلت.
int runTest(const char email[], bool expected)
{
    bool actual = isValidEmail(email);

    if (email == nullptr) {
        std::cout << "<null>";
    } else {
        std::cout << '"';
        for (int i = 0; email[i] != '\0'; i++) {
            if (email[i] == '\n') {
                std::cout << "\\n";
            } else {
                std::cout << email[i];
            }
        }
        std::cout << '"';
    }

    std::cout << " | expected: " << expected << " | actual: " << actual;
    if (actual == expected) {
        std::cout << " | PASS\n";
        return 0;
    }

    std::cout << " | FAIL\n";
    return 1;
}

int main()
{
    int failed = 0;
    std::cout << "Email validation (1 = valid, 0 = invalid)\n";

    // الوسيط الثاني هو النتيجة المتوقعة. نجمع الحالات التي فشلت.
    failed += runTest("patient@example.com", true);
    failed += runTest("First.Last+tag@care.example.ly", true);
    failed += runTest("patient_2@my-clinic.ly", true);
    failed += runTest(nullptr, false);
    failed += runTest("", false);
    failed += runTest("patient.example.com", false);
    failed += runTest("patient@@example.com", false);
    failed += runTest("@example.com", false);
    failed += runTest("patient@", false);
    failed += runTest("patient@localhost", false);
    failed += runTest(".patient@example.com", false);
    failed += runTest("patient.@example.com", false);
    failed += runTest("a..b@example.com", false);
    failed += runTest("patient@example..com", false);
    failed += runTest("patient@example.com.", false);
    failed += runTest("patient@.example.com", false);
    failed += runTest("patient@-example.com", false);
    failed += runTest("patient@example-.com", false);
    failed += runTest("patient@my_clinic.ly", false);
    failed += runTest("first last@example.com", false);
    failed += runTest("patient@example.com\n", false);

    std::cout << 21 - failed << " passed, " << failed << " failed\n";
    if (failed > 0) {
        return 1;
    }
    return 0;
}
