@echo off
setlocal

where emcmake >nul 2>nul
if errorlevel 1 (
    echo [ERROR] Khong tim thay emcmake.
    echo Hay cai Emscripten SDK va chay emsdk_env.bat, hoac de GitHub Actions tu build cho ban.
    pause
    exit /b 1
)

where cmake >nul 2>nul
if errorlevel 1 (
    echo [ERROR] Khong tim thay CMake trong PATH.
    pause
    exit /b 1
)

if exist build-web rmdir /s /q build-web

emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release -DPLATFORM=Web
if errorlevel 1 goto :failed

cmake --build build-web --config Release --parallel
if errorlevel 1 goto :failed

echo.
echo [OK] Web build da tao tai build-web\site
 echo Mo localhost bang lenh:
echo   py -m http.server 8000 --directory build-web\site
echo Sau do truy cap http://localhost:8000/
pause
exit /b 0

:failed
echo.
echo [ERROR] Build that bai. Hay gui log loi de kiem tra.
pause
exit /b 1
