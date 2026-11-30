// الواجب 10: التحقق من صيغة البريد الإلكتروني في نظام Mentcare.
#include <iostream>
using namespace std;

const int MIN_TLD_LENGTH = 2;

bool isLetterOrDigit(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

bool isLocalChar(char c)
{
    return isLetterOrDigit(c) || c == '.' || c == '_' ||
           c == '%' || c == '+' || c == '-';
}

bool isDomainChar(char c)
{
    return isLetterOrDigit(c) || c == '.' || c == '-';
}

// نرجع مكان @ إذا ظهرت مرة واحدة. في باقي الحالات نرجع -1.
int findSingleAt(const char email[])
{
    int position = -1;
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') {
            if (position != -1) {
                return -1;
            }
            position = i;
        }
    }
    return position;
}

// نفحص المحارف من بداية الجزء إلى ما قبل نهايته.
bool isValidPart(const char email[], int start, int end, bool isDomain)
{
    if (start >= end || email[start] == '.' || email[end - 1] == '.') {
        return false;
    }

    for (int i = start; i < end; i++) {
        char c = email[i];
        if (isDomain) {
            if (!isDomainChar(c)) {
                return false;
            }
            // الشرطة مسموحة داخل مقطع النطاق فقط.
            if (c == '-' && (i == start || i == end - 1 ||
                             email[i - 1] == '.' || email[i + 1] == '.')) {
                return false;
            }
        } else if (!isLocalChar(c)) {
            return false;
        }

        if (c == '.' && i > start && email[i - 1] == '.') {
            return false;
        }
    }
    return true;
}

// نحسب طول الجزء اللي يجي بعد آخر نقطة في النطاق.
bool hasValidTld(const char email[], int domainStart, int end)
{
    int lastDot = -1;
    for (int i = domainStart; i < end; i++) {
        if (email[i] == '.') {
            lastDot = i;
        }
    }
    return lastDot != -1 && end - lastDot - 1 >= MIN_TLD_LENGTH;
}

bool isValidEmail(const char email[])
{
    if (email == nullptr) {
        return false;
    }

    int at = findSingleAt(email);
    if (at == -1) {
        return false;
    }

    // الرمز '\0' يحدد نهاية النص.
    int length = 0;
    while (email[length] != '\0') {
        length++;
    }

    // نفحص الجزء قبل @ وبعدها.
    if (!isValidPart(email, 0, at, false)) {
        return false;
    }
    if (!isValidPart(email, at + 1, length, true)) {
        return false;
    }
    return hasValidTld(email, at + 1, length);
}

int passed = 0;
int failed = 0;

// نشغّل حالة واحدة ونطبع النتيجة المتوقعة والفعلية.
void check(const char name[], const char input[], bool expected)
{
    bool actual = isValidEmail(input);
    if (actual == expected) {
        passed++;
        cout << "[PASS] ";
    } else {
        failed++;
        cout << "[FAIL] ";
    }

    cout << name << " | input: ";
    if (input == nullptr) {
        cout << "<null>";
    } else {
        cout << '"';
        for (int i = 0; input[i] != '\0'; i++) {
            // نعرض رمز السطر الجديد في نفس سطر الاختبار.
            if (input[i] == '\n') {
                cout << "\\n";
            } else {
                cout << input[i];
            }
        }
        cout << '"';
    }
    cout << " | expected: " << expected
         << " | actual: " << actual << endl;
}

int main()
{
    // نطبع القيم المنطقية بصيغة true وfalse.
    cout << boolalpha;

    // المجموعة الأولى: عنوان صحيح.
    check("T1 valid simple email", "patient@mentcare.ly", true);

    // المجموعة الثانية: مدخل فارغ أو علامة @ مفقودة.
    check("T2 empty address", "", false);
    check("T3 missing @", "patientmentcare.ly", false);

    // المجموعة الثالثة: علامة @ والجزآن قبلها وبعدها.
    check("T4 two @ symbols", "patient@x@mentcare.ly", false);
    check("T5 empty local part", "@mentcare.ly", false);
    check("T6 empty domain", "patient@", false);

    // المجموعة الرابعة: النقاط وطول نهاية النطاق.
    check("T7 no domain dot", "patient@mentcare", false);
    check("T8 leading domain dot", "patient@.ly", false);
    check("T9 trailing domain dot", "patient@mentcare.", false);
    check("T10 consecutive domain dots", "patient@mentcare..ly", false);
    check("T11 short TLD", "patient@mentcare.l", false);

    // المجموعة الخامسة: المحارف ومواقع النقاط قبل علامة @.
    check("T12 space in address", "dr sara@mentcare.ly", false);
    check("T13 illegal character", "dr#sara@mentcare.ly", false);
    check("T14 leading local dot", ".dr.sara@mentcare.ly", false);
    check("T15 trailing local dot", "dr.sara.@mentcare.ly", false);
    check("T16 consecutive local dots", "dr..sara@mentcare.ly", false);
    check("T17 valid complex email", "dr.sara_ali+1@clinic-1.mentcare.ly", true);
    check("T18 percent in local part", "dr%sara@mentcare.ly", true);

    // حالات إضافية.
    check("T19 null input", nullptr, false);
    check("T20 leading domain hyphen", "patient@-mentcare.ly", false);
    check("T21 trailing domain hyphen", "patient@mentcare-.ly", false);
    check("T22 domain underscore", "patient@my_clinic.ly", false);
    check("T23 trailing newline", "patient@mentcare.ly\n", false);

    cout << endl << "Passed: " << passed << "  Failed: " << failed << endl;
    if (failed > 0) {
        return 1;
    }
    return 0;
}
