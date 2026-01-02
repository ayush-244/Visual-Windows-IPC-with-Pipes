/*
 * Named Pipe (FIFO) Client Implementation
 * Windows IPC - Visual Implementation
 * 
 * This program demonstrates named pipe communication acting as a client.
 * The client connects to an existing named pipe server and exchanges
 * messages bidirectionally.
 */

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PIPE_NAME "\\\\.\\pipe\\MyNamedPipe"
#define BUFFER_SIZE 1024

int main() {
    HANDLE hPipe;
    DWORD dwRead, dwWritten;
    char buffer[BUFFER_SIZE];
    
    printf("========================================\n");
    printf("  Named Pipe (FIFO) Client\n");
    printf("  Windows Inter-Process Communication\n");
    printf("========================================\n\n");
    
    printf("[CLIENT] Attempting to connect to named pipe: %s\n", PIPE_NAME);
    printf("[CLIENT] Waiting for server...\n");
    
    // Try to connect to named pipe (with retries)
    int retries = 5;
    while (retries > 0) {
        hPipe = CreateFile(
            PIPE_NAME,          // Pipe name
            GENERIC_READ |      // Read access
            GENERIC_WRITE,      // Write access
            0,                  // No sharing
            NULL,               // Default security attributes
            OPEN_EXISTING,      // Opens existing pipe
            0,                  // Default attributes
            NULL                // No template file
        );
        
        if (hPipe != INVALID_HANDLE_VALUE) {
            break;  // Connected successfully
        }
        
        if (GetLastError() != ERROR_PIPE_BUSY) {
            printf("[CLIENT] Error connecting to pipe: %d\n", GetLastError());
            return 1;
        }
        
        printf("[CLIENT] Pipe is busy, retrying... (%d attempts remaining)\n", retries);
        retries--;
        Sleep(1000);  // Wait 1 second before retry
    }
    
    if (hPipe == INVALID_HANDLE_VALUE) {
        printf("[CLIENT] Could not connect to pipe after retries\n");
        return 1;
    }
    
    // Set read mode to message mode
    DWORD dwMode = PIPE_READMODE_MESSAGE;
    if (!SetNamedPipeHandleState(hPipe, &dwMode, NULL, NULL)) {
        printf("[CLIENT] Error setting pipe mode: %d\n", GetLastError());
        CloseHandle(hPipe);
        return 1;
    }
    
    printf("[CLIENT] Successfully connected to server!\n\n");
    printf("=== CONNECTED TO SERVER ===\n\n");
    
    // Client reads welcome message from server
    printf("[CLIENT] Waiting for welcome message from server...\n");
    if (ReadFile(hPipe, buffer, BUFFER_SIZE - 1, &dwRead, NULL)) {
        buffer[dwRead] = '\0';
        printf("  [RECEIVED] %s\n\n", buffer);
    } else {
        printf("[CLIENT] Error reading from pipe: %d\n", GetLastError());
        CloseHandle(hPipe);
        return 1;
    }
    
    Sleep(500);
    
    // Client sends message to server
    printf("[CLIENT] Sending message to server...\n");
    strcpy(buffer, "Hello from client! Client is connected and ready.");
    if (WriteFile(hPipe, buffer, (DWORD)strlen(buffer), &dwWritten, NULL)) {
        printf("  [SENT] %s\n\n", buffer);
    } else {
        printf("[CLIENT] Error writing to pipe: %d\n", GetLastError());
        CloseHandle(hPipe);
        return 1;
    }
    
    // Client reads response from server
    printf("[CLIENT] Waiting for server response...\n");
    if (ReadFile(hPipe, buffer, BUFFER_SIZE - 1, &dwRead, NULL)) {
        buffer[dwRead] = '\0';
        printf("  [RECEIVED] %s\n\n", buffer);
    } else {
        printf("[CLIENT] Error reading from pipe: %d\n", GetLastError());
        CloseHandle(hPipe);
        return 1;
    }
    
    Sleep(500);
    
    // Client sends another message
    printf("[CLIENT] Sending another message to server...\n");
    strcpy(buffer, "Client acknowledges server's message. Communication working perfectly!");
    if (WriteFile(hPipe, buffer, (DWORD)strlen(buffer), &dwWritten, NULL)) {
        printf("  [SENT] %s\n\n", buffer);
    } else {
        printf("[CLIENT] Error writing to pipe: %d\n", GetLastError());
        CloseHandle(hPipe);
        return 1;
    }
    
    // Client reads final message from server
    printf("[CLIENT] Waiting for final message from server...\n");
    if (ReadFile(hPipe, buffer, BUFFER_SIZE - 1, &dwRead, NULL)) {
        buffer[dwRead] = '\0';
        printf("  [RECEIVED] %s\n\n", buffer);
    } else {
        printf("[CLIENT] Error reading from pipe: %d\n", GetLastError());
        CloseHandle(hPipe);
        return 1;
    }
    
    printf("=== DISCONNECTING FROM SERVER ===\n");
    
    // Close pipe handle
    CloseHandle(hPipe);
    
    printf("\n[CLIENT] Connection closed.\n");
    printf("[CLIENT] Client shutting down...\n");
    
    return 0;
}

