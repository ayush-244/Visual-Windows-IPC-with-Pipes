@echo off
REM Windows Compilation Script for IPC Project
REM This script compiles all IPC programs using Microsoft Visual C++ or MinGW

echo ========================================
echo   IPC Project - Windows Compilation
echo ========================================
echo.

REM Check if cl.exe (MSVC) is available, otherwise use gcc (MinGW)
where cl.exe >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo Using Microsoft Visual C++ Compiler...
    echo.
    
    echo [1/3] Compiling anonymous_pipe.c...
    cl /Fe:anonymous_pipe.exe anonymous_pipe.c /link /SUBSYSTEM:CONSOLE
    if %ERRORLEVEL% NEQ 0 (
        echo ERROR: Failed to compile anonymous_pipe.c
        pause
        exit /b 1
    )
    
    echo [2/3] Compiling named_pipe_server.c...
    cl /Fe:named_pipe_server.exe named_pipe_server.c /link /SUBSYSTEM:CONSOLE
    if %ERRORLEVEL% NEQ 0 (
        echo ERROR: Failed to compile named_pipe_server.c
        pause
        exit /b 1
    )
    
    echo [3/3] Compiling named_pipe_client.c...
    cl /Fe:named_pipe_client.exe named_pipe_client.c /link /SUBSYSTEM:CONSOLE
    if %ERRORLEVEL% NEQ 0 (
        echo ERROR: Failed to compile named_pipe_client.c
        pause
        exit /b 1
    )
    
    echo.
    echo ========================================
    echo   Compilation Successful!
    echo ========================================
    echo.
    echo Generated executables:
    echo   - anonymous_pipe.exe
    echo   - named_pipe_server.exe
    echo   - named_pipe_client.exe
    echo.
) else (
    REM Try using gcc (MinGW)
    where gcc.exe >nul 2>&1
    if %ERRORLEVEL% EQU 0 (
        echo Using MinGW GCC Compiler...
        echo.
        
        echo [1/3] Compiling anonymous_pipe.c...
        gcc -o anonymous_pipe.exe anonymous_pipe.c
        if %ERRORLEVEL% NEQ 0 (
            echo ERROR: Failed to compile anonymous_pipe.c
            pause
            exit /b 1
        )
        
        echo [2/3] Compiling named_pipe_server.c...
        gcc -o named_pipe_server.exe named_pipe_server.c
        if %ERRORLEVEL% NEQ 0 (
            echo ERROR: Failed to compile named_pipe_server.c
            pause
            exit /b 1
        )
        
        echo [3/3] Compiling named_pipe_client.c...
        gcc -o named_pipe_client.exe named_pipe_client.c
        if %ERRORLEVEL% NEQ 0 (
            echo ERROR: Failed to compile named_pipe_client.c
            pause
            exit /b 1
        )
        
        echo.
        echo ========================================
        echo   Compilation Successful!
        echo ========================================
        echo.
        echo Generated executables:
        echo   - anonymous_pipe.exe
        echo   - named_pipe_server.exe
        echo   - named_pipe_client.exe
        echo.
    ) else (
        echo ERROR: No C compiler found!
        echo.
        echo Please install one of the following:
        echo   1. Microsoft Visual Studio (with C++ tools)
        echo   2. MinGW-w64 (GCC for Windows)
        echo.
        echo For MinGW, download from: https://www.mingw-w64.org/
        pause
        exit /b 1
    )
)

pause

