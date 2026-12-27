@echo off
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 || goto fin
cmake --build build --config Release --parallel || goto fin
echo.
echo VST3 en build\VocesSubliminales_artefacts\Release\VST3
:fin
pause
