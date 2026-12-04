@echo off
rem Kuzey 6 VST3'u sistem VST3 klasorune kopyalar. Yonetici olarak calistirin.
setlocal
cd /d "%~dp0"
net session >nul 2>nul
if errorlevel 1 (
  echo [HATA] Bu dosyayi sag tiklayip "Yonetici olarak calistir" ile acin.
  pause
  exit /b 1
)
set "SRC=build\Kuzey6_artefacts\Release\VST3\Kuzey 6.vst3"
if not exist "%SRC%" (
  echo [HATA] Once build.bat ile derleyin. Bulunamadi: %SRC%
  pause
  exit /b 1
)
set "DST=%CommonProgramFiles%\VST3\Kuzey 6.vst3"
if exist "%DST%" rmdir /s /q "%DST%"
xcopy "%SRC%" "%DST%\" /E /I /Y /Q
if errorlevel 1 (
  echo [HATA] Kopyalama basarisiz.
) else (
  echo TAMAM: %DST%
  echo DAW'inizda eklenti taramasini yenileyin.
)
pause
