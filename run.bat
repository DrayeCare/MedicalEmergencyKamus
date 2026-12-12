@echo off
setlocal
cd /d "%~dp0"

where cmake >nul 2>nul
if errorlevel 1 (
    echo [run] CMake tidak ditemukan di PATH.
    exit /b 1
)

set "GEN_ARGS="
where mingw32-make >nul 2>nul && set "GEN_ARGS=-G "MinGW Makefiles""

set "BUILD_FWD=%CD:\=/%/build"
if exist "build\CMakeCache.txt" (
    findstr /i /x /c:"CMAKE_CACHEFILE_DIR:INTERNAL=%BUILD_FWD%" "build\CMakeCache.txt" >nul
    if errorlevel 1 (
        echo [run] Cache build dari folder lain terdeteksi, menyiapkan ulang...
        rmdir /s /q build
    )
)

if not exist "build\CMakeCache.txt" (
    echo [run] Menyiapkan build ^(pertama kali saja^)...
    cmake -S . -B build %GEN_ARGS%
    if errorlevel 1 goto :error
)

echo [run] Membangun kamus...
cmake --build build
if errorlevel 1 goto :error

if not exist "build\SDL2.dll" (
    for %%D in (SDL2.dll) do if not "%%~$PATH:D"=="" copy /y "%%~$PATH:D" "build\SDL2.dll" >nul
)

echo [run] Menjalankan kamus...
"build\kamus.exe" %*
goto :eof

:error
echo.
echo [run] Build gagal. Periksa pesan error di atas.
exit /b 1
