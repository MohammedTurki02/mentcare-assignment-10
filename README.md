# Mentcare — واجب هندسة البرمجيات رقم 10

مشروع C++ مستقل لتطبيق دورة TDD على الدالة `isValidEmail`. تفاصيل القواعد ونتائج المراحل في [التقرير](REPORT.md).

## تشغيل الاختبارات

افتح مجلد المشروع في VS Code. تأكد من توفر مترجم `g++` في `PATH`، ثم اختر `Tasks: Run Task` من لوحة الأوامر واختر `Run email tests`.

يمكنك أيضاً بناء المشروع من الطرفية داخل المجلد.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror email_validator.cpp tests.cpp -o email-tests
./email-tests
```

في Windows استخدم `-o email-tests.exe` ثم شغّل `.\email-tests.exe` في PowerShell.
