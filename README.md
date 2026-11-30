# Mentcare — واجب هندسة البرمجيات رقم 10

مشروع C++ مستقل لتطبيق دورة TDD على الدالة `isValidEmail`. تفاصيل القواعد ونتائج المراحل في [التقرير](REPORT.md).

## تشغيل الاختبارات

افتح مجلد المشروع في VS Code. تأكد من توفر مترجم `g++` في `PATH`، ثم اضغط **Ctrl+Shift+B** لبناء الملفين وتشغيل الاختبارات. يمكنك أيضاً اختيار `Run email tests` من قائمة `Tasks: Run Task`.

يمكنك أيضاً بناء المشروع من الطرفية داخل المجلد.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror email_validator.cpp tests.cpp -o email-tests
./email-tests
```

في Windows استخدم `-o email-tests.exe` ثم شغّل `.\email-tests.exe` في PowerShell.

### أخطاء التشغيل في VS Code

- `undefined reference to isValidEmail` أو `undefined reference to main`: جرى بناء ملف واحد. افتح مجلد المشروع بالكامل واضغط **Ctrl+Shift+B**. زر تشغيل الملف المفتوح قد يبني ملفاً واحداً.
- `g++ is not recognized` أو `g++ not found`: تأكد أن أمر `g++ --version` يعمل من طرفية VS Code.
- بعد التشغيل الناجح تظهر النتيجة `21 passed, 0 failed`.

## التشغيل في Code::Blocks

فك ضغط المشروع وافتح ملف `Mentcare.cbp` من **File → Open**. اضغط **F9** لاختيار **Build and Run** وبناء الملفين معاً باستخدام GNU GCC Compiler. تظهر النتيجة `21 passed, 0 failed`.
