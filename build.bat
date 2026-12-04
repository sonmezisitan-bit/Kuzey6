@echo off
rem Kuzey 6 - Windows derleme betigi
rem Gerekenler: Visual Studio 2022 (veya Build Tools) "C++ ile masaustu gelistirme", CMake 3.22+
rem Istege bagli: Inno Setup 6 (kurulum dosyasi .exe uretmek icin)
setlocal
cd /d "%~dp0"

where cmake >nul 2>nul
if errorlevel 1 goto :nocmake

echo.
echo [1/3] Proje yapilandiriliyor (ilk seferde JUCE indirilir, birkac dakika surebilir)...
cmake -B build -A x64
if errorlevel 1 goto :fail

echo.
echo [2/3] Derleniyor...
cmake --build build --config Release --parallel
if errorlevel 1 goto :fail

echo.
echo VST3 hazir: build\Kuzey6_artefacts\Release\VST3\Kuzey 6.vst3
echo Bagimsiz uygulama: build\Kuzey6_artefacts\Release\Standalone\Kuzey 6.exe

echo.
echo [3/3] Kurulum dosyasi olusturuluyor...
set "ISCC=%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe"
if not exist "%ISCC%" set "ISCC=%ProgramFiles%\Inno Setup 6\ISCC.exe"
if not exist "%ISCC%" set "ISCC=%LocalAppData%\Programs\Inno Setup 6\ISCC.exe"
if not exist "%ISCC%" goto :noinno
"%ISCC%" installer\Kuzey6.iss
if errorlevel 1 goto :fail
echo.
echo TAMAM. Kurulum dosyasi: dist\Kuzey6-Setup-1.0.0.exe
goto :end

:noinno
echo Inno Setup bulunamadi, kurulum dosyasi atlandi.
echo Eklentiyi dogrudan kurmak icin install.bat dosyasini YONETICI olarak calistirin.
goto :end

:nocmake
echo [HATA] CMake bulunamadi. https://cmake.org/download adresinden kurun
echo (kurulumda "Add CMake to the system PATH" secenegini isaretleyin).
goto :end

:fail
echo.
echo [HATA] Derleme basarisiz oldu. Yukaridaki mesajlara bakin.

:end
echo.
pause
