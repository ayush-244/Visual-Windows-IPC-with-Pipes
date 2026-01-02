@echo off
REM Run Named Pipe Demo
REM This script starts the server and client in separate windows

echo ========================================
echo   Named Pipe Demo - Starting Server
echo ========================================
echo.
echo Server window will open. Then this window will start the client.
echo.
timeout /t 2 /nobreak >nul

REM Start server in a new window
start "Named Pipe Server" cmd /k "named_pipe_server.exe"

REM Wait a moment for server to start
timeout /t 2 /nobreak >nul

REM Start client in current window
echo ========================================
echo   Named Pipe Demo - Starting Client
echo ========================================
echo.
named_pipe_client.exe

pause

