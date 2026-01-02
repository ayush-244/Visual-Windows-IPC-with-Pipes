/*
 * Anonymous Pipe Implementation (Bidirectional Parent-Child Communication)
 * Windows IPC - Visual Implementation
 * 
 * This program demonstrates bidirectional communication between parent and child processes
 * using anonymous pipes on Windows.
 */

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function to write to pipe with error handling
BOOL WriteToPipe(HANDLE hPipe, const char* message) {
    DWORD dwWritten;
    DWORD len = (DWORD)strlen(message);
    
    if (!WriteFile(hPipe, message, len, &dwWritten, NULL)) {
        printf("Error writing to pipe: %d\n", GetLastError());
        return FALSE;
    }
    
    printf("  [SENT] %s\n", message);
    return TRUE;
}

// Function to read from pipe with error handling
BOOL ReadFromPipe(HANDLE hPipe, char* buffer, DWORD bufferSize) {
    DWORD dwRead;
    
    if (!ReadFile(hPipe, buffer, bufferSize - 1, &dwRead, NULL)) {
        printf("Error reading from pipe: %d\n", GetLastError());
        return FALSE;
    }
    
    buffer[dwRead] = '\0';
    printf("  [RECEIVED] %s\n", buffer);
    return TRUE;
}

// Child process function
void ChildProcess(HANDLE hReadPipe, HANDLE hWritePipe) {
    char buffer[BUFFER_SIZE];
    
    // Force output to appear (flush immediately)
    fflush(stdout);
    fflush(stderr);
    
    printf("\n=== CHILD PROCESS (PID: %d) ===\n", GetCurrentProcessId());
    fflush(stdout);
    
    // Child reads from parent
    printf("\n[CHILD] Waiting for message from parent...\n");
    if (!ReadFromPipe(hReadPipe, buffer, BUFFER_SIZE)) {
        exit(1);
    }
    
    Sleep(1000); // Simulate processing
    
    // Child sends response to parent
    printf("\n[CHILD] Sending response to parent...\n");
    strcpy(buffer, "Hello from child! Child process is running successfully.");
    if (!WriteToPipe(hWritePipe, buffer)) {
        exit(1);
    }
    
    Sleep(500);
    
    // Child reads another message
    printf("\n[CHILD] Waiting for another message...\n");
    if (!ReadFromPipe(hReadPipe, buffer, BUFFER_SIZE)) {
        exit(1);
    }
    
    // Final response
    printf("\n[CHILD] Sending final message...\n");
    strcpy(buffer, "Child process terminating. Goodbye!");
    if (!WriteToPipe(hWritePipe, buffer)) {
        exit(1);
    }
    
    // Close handles
    CloseHandle(hReadPipe);
    CloseHandle(hWritePipe);
    
    printf("\n=== CHILD PROCESS EXITING ===\n");
    exit(0);
}

// Parent process function
void ParentProcess(HANDLE hReadPipe, HANDLE hWritePipe, PROCESS_INFORMATION pi, HANDLE hChildReadPipe, HANDLE hChildWritePipe) {
    char buffer[BUFFER_SIZE];
    
    printf("\n=== PARENT PROCESS (PID: %d) ===\n", GetCurrentProcessId());
    
    // Verify handles are valid
    if (hWritePipe == INVALID_HANDLE_VALUE || hReadPipe == INVALID_HANDLE_VALUE) {
        printf("Error: Invalid pipe handles!\n");
        CloseHandle(hChildReadPipe);
        CloseHandle(hChildWritePipe);
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        exit(1);
    }
    
    // Check if child process is still running
    DWORD exitCode;
    if (GetExitCodeProcess(pi.hProcess, &exitCode) && exitCode != STILL_ACTIVE) {
        printf("Error: Child process has already exited with code %d!\n", exitCode);
        CloseHandle(hChildReadPipe);
        CloseHandle(hChildWritePipe);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        exit(1);
    }
    
    printf("[PARENT] Child process is running (PID: %d)\n", pi.dwProcessId);
    
    // Wait for child process to fully start
    Sleep(300);
    
    // Parent sends initial message to child
    printf("\n[PARENT] Sending initial message to child...\n");
    strcpy(buffer, "Hello from parent! This is a bidirectional communication test.");
    if (!WriteToPipe(hWritePipe, buffer)) {
        // Close child handles if write fails
        CloseHandle(hChildReadPipe);
        CloseHandle(hChildWritePipe);
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        exit(1);
    }
    
    // Now it's safe to close child's handles - communication has started
    CloseHandle(hChildReadPipe);
    CloseHandle(hChildWritePipe);
    
    Sleep(500);
    
    // Parent reads response from child
    printf("\n[PARENT] Waiting for child response...\n");
    if (!ReadFromPipe(hReadPipe, buffer, BUFFER_SIZE)) {
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        exit(1);
    }
    
    Sleep(500);
    
    // Parent sends another message
    printf("\n[PARENT] Sending second message to child...\n");
    strcpy(buffer, "Parent acknowledges child's message. Communication working!");
    if (!WriteToPipe(hWritePipe, buffer)) {
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        exit(1);
    }
    
    Sleep(500);
    
    // Parent reads final message from child
    printf("\n[PARENT] Waiting for final child message...\n");
    if (!ReadFromPipe(hReadPipe, buffer, BUFFER_SIZE)) {
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        exit(1);
    }
    
    printf("\n[PARENT] Waiting for child process to terminate...\n");
    WaitForSingleObject(pi.hProcess, INFINITE);
    
    GetExitCodeProcess(pi.hProcess, &exitCode);
    printf("[PARENT] Child process exited with code: %d\n", exitCode);
    
    // Close handles
    CloseHandle(hReadPipe);
    CloseHandle(hWritePipe);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    
    printf("\n=== PARENT PROCESS COMPLETED ===\n");
}

int main(int argc, char* argv[]) {
    HANDLE hParentReadPipe, hParentWritePipe;  // Parent's handles
    HANDLE hChildReadPipe, hChildWritePipe;    // Child's handles
    PROCESS_INFORMATION pi;
    STARTUPINFO si;
    SECURITY_ATTRIBUTES sa;
    char cmdLine[512];
    
    // Check if we are the child process
    if (argc > 1 && strcmp(argv[1], "child") == 0) {
        // We are the child process - use standard handles
        HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
        HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
        
        if (hInput == INVALID_HANDLE_VALUE || hOutput == INVALID_HANDLE_VALUE) {
            fprintf(stderr, "[CHILD] Error: Invalid standard handles! Input: %p, Output: %p\n", 
                    (void*)hInput, (void*)hOutput);
            return 1;
        }
        
        ChildProcess(hInput, hOutput);
        return 0;
    }
    
    // We are the parent process
    printf("========================================\n");
    printf("  Anonymous Pipe IPC Implementation\n");
    printf("  Windows Inter-Process Communication\n");
    printf("========================================\n");
    
    // Set up security attributes for inheritable handles
    sa.nLength = sizeof(SECURITY_ATTRIBUTES);
    sa.bInheritHandle = TRUE;
    sa.lpSecurityDescriptor = NULL;
    
    // Create pipe for parent-to-child communication
    // Parent writes, child reads
    if (!CreatePipe(&hParentWritePipe, &hChildReadPipe, &sa, 0)) {
        printf("Error creating parent-to-child pipe: %d\n", GetLastError());
        return 1;
    }
    
    // Create pipe for child-to-parent communication
    // Child writes, parent reads
    if (!CreatePipe(&hChildWritePipe, &hParentReadPipe, &sa, 0)) {
        printf("Error creating child-to-parent pipe: %d\n", GetLastError());
        CloseHandle(hParentWritePipe);
        CloseHandle(hChildReadPipe);
        return 1;
    }
    
    // Make sure parent's handles are not inherited
    SetHandleInformation(hParentReadPipe, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(hParentWritePipe, HANDLE_FLAG_INHERIT, 0);
    
    // Prepare child process creation
    ZeroMemory(&si, sizeof(STARTUPINFO));
    si.cb = sizeof(STARTUPINFO);
    si.hStdInput = hChildReadPipe;   // Child reads from this
    si.hStdOutput = hChildWritePipe; // Child writes to this
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    si.dwFlags |= STARTF_USESTDHANDLES;
    
    // Create command line for child process (pass executable name and "child" argument)
    char fullPath[MAX_PATH];
    if (GetFullPathNameA(argv[0], sizeof(fullPath), fullPath, NULL) > 0) {
        sprintf(cmdLine, "\"%s\" child", fullPath);
    } else {
        sprintf(cmdLine, "\"%s\" child", argv[0]);
    }
    
    printf("\n[PARENT] Creating child process...\n");
    printf("[PARENT] Command line: %s\n", cmdLine);
    
    // Create child process
    if (!CreateProcess(NULL, cmdLine, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) {
        printf("Error creating child process: %d\n", GetLastError());
        printf("Note: This program should be run directly (it will spawn itself as child)\n");
        CloseHandle(hParentReadPipe);
        CloseHandle(hParentWritePipe);
        CloseHandle(hChildReadPipe);
        CloseHandle(hChildWritePipe);
        return 1;
    }
    
    // Wait for child process to fully start and initialize
    WaitForInputIdle(pi.hProcess, INFINITE);
    Sleep(500);
    
    // Don't close child's handles yet - keep them open until communication starts
    // Closing them too early might cause write failures
    // We'll close them after first successful write
    
    // Parent process continues
    ParentProcess(hParentReadPipe, hParentWritePipe, pi, hChildReadPipe, hChildWritePipe);
    
    return 0;
}

