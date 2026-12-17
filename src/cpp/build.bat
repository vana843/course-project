@echo off
rem ============================================================
rem  Сборка курсового проекта "Умный дом" (C++17, MSVC)
rem  Использование: build.bat   (запускать из папки src\cpp)
rem ============================================================
setlocal

rem --- Ищем vcvars64.bat в типовых местах установки Visual Studio ---
set "VCVARS="
for %%P in (
    "C:\Program Files\Microsoft Visual Studio\18\Insiders\VC\Auxiliary\Build\vcvars64.bat"
    "C:\Program Files\Microsoft Visual Studio\22\Community\VC\Auxiliary\Build\vcvars64.bat"
    "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
) do (
    if exist %%P set "VCVARS=%%~P"
)

if not defined VCVARS (
    echo [ОШИБКА] vcvars64.bat не найден. Установите Visual Studio с компонентом C++.
    exit /b 1
)

call "%VCVARS%" >nul 2>&1

cl /nologo /EHsc /utf-8 /std:c++17 /W4 /Fe:smarthome.exe ^
   base_device.cpp device_log.cpp house.cpp lamp.cpp main.cpp motion_sensor.cpp zone.cpp

if errorlevel 1 (
    echo [ОШИБКА] Сборка не удалась.
    exit /b 1
)

echo.
echo [OK] Собрано: smarthome.exe
echo Запуск демонстрации: smarthome.exe ^< input.txt
