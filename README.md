# Mentcare — واجب هندسة البرمجيات رقم 10

مشروع C++ مستقل لتطبيق دورة TDD على الدالة `isValidEmail`. تفاصيل القواعد ونتائج المراحل في [التقرير](REPORT.md).

## تشغيل الاختبارات

افتح مجلد المشروع في VS Code. تأكد من توفر مترجم `g++` في `PATH`، ثم اضغط **Ctrl+Shift+B** لبناء `main.cpp` وتشغيل الاختبارات. يمكنك أيضاً اختيار `Run email tests` من قائمة `Tasks: Run Task`.

يمكنك أيضاً بناء المشروع من الطرفية داخل المجلد.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror main.cpp -o email-tests
./email-tests
```

في Windows استخدم `-o email-tests.exe` ثم شغّل `.\email-tests.exe` في PowerShell.

### أخطاء التشغيل في VS Code

- `g++ is not recognized` أو `g++ not found`: تأكد أن أمر `g++ --version` يعمل من طرفية VS Code.
- بعد التشغيل الناجح تظهر النتيجة `Passed: 23  Failed: 0`.

## التشغيل في Code::Blocks

فك ضغط المشروع وافتح ملف `Mentcare.cbp` من **File → Open**. اضغط **F9** لاختيار **Build and Run** وبناء `main.cpp` باستخدام GNU GCC Compiler. تظهر النتيجة `Passed: 23  Failed: 0`.

كل الكود في `main.cpp`. يعرض البرنامج المدخل والنتيجة المتوقعة والفعلية لكل حالة، ثم يطبع ملخص النجاح والفشل. يمكنك أيضاً فتح الملف وحده في Code::Blocks وبناؤه مباشرة.
