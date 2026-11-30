@echo off
setlocal
rem Run in an x64 Native Tools Command Prompt for Visual Studio 2022.
rc /nologo /fo calculator.res calculator.rc
if errorlevel 1 exit /b %errorlevel%
cl /nologo /EHsc /std:c++17 /utf-8 main.cpp calculator.res /link /SUBSYSTEM:WINDOWS /OUT:calculator.exe
exit /b %errorlevel%
