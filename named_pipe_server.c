/*
 * Named Pipe (FIFO) Server Implementation
 * Windows IPC - Visual Implementation
 * 
 * This program demonstrates named pipe communication acting as a server.
 * The server creates a named pipe, waits for client connections, and
 * exchanges messages bidirectionally.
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
    BOOL bConnected = FALSE;
    
    printf("========================================\n");
    printf("  Named Pipe (FIFO) Server\n");
    printf("  Windows Inter-Process Communication\n");
    printf("========================================\n\n");
    
    printf("[SERVER] Creating named pipe: %s\n", PIPE_NAME);
    
    // Create named pipe
    hPipe = CreateNamedPipe(
        PIPE_NAME,              // Pipe name
        PIPE_ACCESS_DUPLEX,     // Open mode: bidirectional
        PIPE_TYPE_MESSAGE |     // Message type pipe
        PIPE_READMODE_MESSAGE | // Message read mode
        PIPE_WAIT,              // Blocking mode
        1,                      // Max instances
        BUFFER_SIZE,            // Output buffer size
        BUFFER_SIZE,            // Input buffer size
        0,                      // Default timeout
        NULL                    // Default security attributes
    );
    
    if (hPipe == INVALID_HANDLE_VALUE) {
        printf("[SERVER] Error creating named pipe: %d\n", GetLastError());
        return 1;
    }
    
    printf("[SERVER] Named pipe created successfully.\n");
    printf("[SERVER] Waiting for client connection...\n\n");
    
    // Wait for client to connect
    bConnected = ConnectNamedPipe(hPipe, NULL) ? 
        TRUE : (GetLastError() == ERROR_PIPE_CONNECTED);
    
    if (bConnected) {
        printf("=== CLIENT CONNECTED ===\n\n");
        
        // Server sends welcome message
        printf("[SERVER] Sending welcome message to client...\n");
        strcpy(buffer, "Welcome to the Named Pipe Server! Server is ready.");
        if (WriteFile(hPipe, buffer, (DWORD)strlen(buffer), &dwWritten, NULL)) {
            printf("  [SENT] %s\n\n", buffer);
        } else {
            printf("[SERVER] Error writing to pipe: %d\n", GetLastError());
        }
        
        // Server reads message from client
        printf("[SERVER] Waiting for message from client...\n");
        if (ReadFile(hPipe, buffer, BUFFER_SIZE - 1, &dwRead, NULL)) {
            buffer[dwRead] = '\0';
            printf("  [RECEIVED] %s\n\n", buffer);
        } else {
            printf("[SERVER] Error reading from pipe: %d\n", GetLastError());
        }
        
        Sleep(500);
        
        // Server sends response
        printf("[SERVER] Sending response to client...\n");
        strcpy(buffer, "Server acknowledges client's message. Communication established!");
        if (WriteFile(hPipe, buffer, (DWORD)strlen(buffer), &dwWritten, NULL)) {
            printf("  [SENT] %s\n\n", buffer);
        } else {
            printf("[SERVER] Error writing to pipe: %d\n", GetLastError());
        }
        
        // Server reads another message
        printf("[SERVER] Waiting for another message from client...\n");
        if (ReadFile(hPipe, buffer, BUFFER_SIZE - 1, &dwRead, NULL)) {
            buffer[dwRead] = '\0';
            printf("  [RECEIVED] %s\n\n", buffer);
        } else {
            printf("[SERVER] Error reading from pipe: %d\n", GetLastError());
        }
        
        Sleep(500);
        
        // Server sends final message
        printf("[SERVER] Sending final message to client...\n");
        strcpy(buffer, "Server shutting down. Goodbye from server!");
        if (WriteFile(hPipe, buffer, (DWORD)strlen(buffer), &dwWritten, NULL)) {
            printf("  [SENT] %s\n\n", buffer);
        } else {
            printf("[SERVER] Error writing to pipe: %d\n", GetLastError());
        }
        
        printf("=== CLIENT DISCONNECTED ===\n");
    } else {
        printf("[SERVER] Error connecting to client: %d\n", GetLastError());
        CloseHandle(hPipe);
        return 1;
    }
    
    // Close pipe handle
    CloseHandle(hPipe);
    
    printf("\n[SERVER] Named pipe closed.\n");
    printf("[SERVER] Server shutting down...\n");
    
    return 0;
}

