@echo off
chcp 65001 >nul
echo ========================================
echo   OpenGL Demo 打包脚本
echo ========================================

set BUILD_DIR=build\Release
set OUT_DIR=dist\gl_demo

:: 清理旧的发布目录
if exist "%OUT_DIR%" (
    echo [1/5] 清理旧发布目录...
    rmdir /s /q "%OUT_DIR%"
)
mkdir "%OUT_DIR%"

:: 复制可执行文件
echo [2/5] 复制可执行文件...
copy "%BUILD_DIR%\gl_demo.exe" "%OUT_DIR%\" >nul
if errorlevel 1 (
    echo ERROR: 找不到 gl_demo.exe，请先编译项目！
    pause
    exit /b 1
)

:: 复制 DLL
echo [3/5] 复制运行时 DLL...
copy "%BUILD_DIR%\glew32.dll" "%OUT_DIR%\" >nul
copy "%BUILD_DIR%\glfw3.dll"  "%OUT_DIR%\" >nul

:: 复制 shaders
echo [4/5] 复制 Shaders...
xcopy "shaders" "%OUT_DIR%\shaders" /e /i /q >nul

:: 复制 res
echo [5/5] 复制资源文件...
xcopy "res" "%OUT_DIR%\res" /e /i /q >nul

echo.
echo ========================================
echo   打包完成！输出目录：%OUT_DIR%
echo ========================================
echo.
echo 目录内容：
dir "%OUT_DIR%" /b
echo.

:: 可选：打成 ZIP（需要 PowerShell）
set /p MAKE_ZIP="是否打包成 ZIP？(y/n): "
if /i "%MAKE_ZIP%"=="y" (
    echo 正在压缩...
    powershell -Command "Compress-Archive -Path '%OUT_DIR%\*' -DestinationPath 'dist\gl_demo.zip' -Force"
    echo ZIP 已生成：dist\gl_demo.zip
)

echo.
echo 完成！将 dist\gl_demo 文件夹复制到新电脑即可运行。
pause
