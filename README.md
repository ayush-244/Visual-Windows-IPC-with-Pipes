# Visual Implementation of Inter-Process Communication (IPC)

## Project Overview

This project demonstrates **Inter-Process Communication (IPC)** on Windows using two primary mechanisms:

1. **Anonymous Pipes** - Bidirectional communication between parent and child processes
2. **Named Pipes (FIFO)** - Bidirectional communication between separate server and client processes

## Project Structure

```
OS_Project/
│
├── anonymous_pipe.c          # Anonymous pipe implementation (parent-child)
├── named_pipe_server.c       # Named pipe server implementation
├── named_pipe_client.c       # Named pipe client implementation
│
├── compile.bat               # Windows compilation script
├── run_anonymous.bat         # Run anonymous pipe demo
├── run_named_pipe.bat        # Run named pipe demo
│
├── README.md                 # This file (project documentation)
└── GRADING_RUBRIC.md         # Grading rubric for evaluation
```

## Features Implemented

### 1. Anonymous Pipes (Bidirectional)
- ✅ Parent-child process creation using `CreateProcess()`
- ✅ Bidirectional data flow (parent ↔ child)
- ✅ Two anonymous pipes for separate read/write channels
- ✅ Proper handle inheritance and security attributes
- ✅ Error handling and process synchronization

### 2. Named Pipes (FIFO)
- ✅ Named pipe creation using `CreateNamedPipe()`
- ✅ Server-client architecture
- ✅ Bidirectional communication
- ✅ Connection handling with retry logic
- ✅ Message-mode pipes with proper synchronization

## Compilation Instructions

### Prerequisites

You need one of the following C compilers for Windows:

1. **Microsoft Visual Studio** (with C++ tools)
   - Includes `cl.exe` compiler
   - Download from: https://visualstudio.microsoft.com/

2. **MinGW-w64** (GCC for Windows)
   - Includes `gcc.exe` compiler
   - Download from: https://www.mingw-w64.org/
   - Or use installer: https://sourceforge.net/projects/mingw-w64/

### Compilation Steps

#### Option 1: Using the Provided Script (Recommended)

1. Open **Command Prompt** or **PowerShell** in the project directory
2. Run the compilation script:
   ```batch
   compile.bat
   ```
3. The script will automatically detect your compiler and compile all programs
4. Executables will be generated:
   - `anonymous_pipe.exe`
   - `named_pipe_server.exe`
   - `named_pipe_client.exe`

#### Option 2: Manual Compilation

##### Using Microsoft Visual C++ (cl.exe)
```batch
cl /Fe:anonymous_pipe.exe anonymous_pipe.c /link /SUBSYSTEM:CONSOLE
cl /Fe:named_pipe_server.exe named_pipe_server.c /link /SUBSYSTEM:CONSOLE
cl /Fe:named_pipe_client.exe named_pipe_client.c /link /SUBSYSTEM:CONSOLE
```

##### Using MinGW GCC (gcc.exe)
```batch
gcc -o anonymous_pipe.exe anonymous_pipe.c
gcc -o named_pipe_server.exe named_pipe_server.c
gcc -o named_pipe_client.exe named_pipe_client.c
```

## Running and Testing

### Running Anonymous Pipe Demo

#### Option 1: Using the Script
```batch
run_anonymous.bat
```

#### Option 2: Manual Execution
```batch
anonymous_pipe.exe
```

**Expected Output:**
```
========================================
  Anonymous Pipe IPC Implementation
  Windows Inter-Process Communication
========================================

=== PARENT PROCESS (PID: xxxxx) ===

[PARENT] Sending initial message to child...
  [SENT] Hello from parent! This is a bidirectional communication test.

=== CHILD PROCESS (PID: xxxxx) ===

[CHILD] Waiting for message from parent...
  [RECEIVED] Hello from parent! This is a bidirectional communication test.

[CHILD] Sending response to parent...
  [SENT] Hello from child! Child process is running successfully.

[PARENT] Waiting for child response...
  [RECEIVED] Hello from child! Child process is running successfully.

... (continues with more messages) ...
```

### Running Named Pipe Demo

#### Option 1: Using the Script (Recommended)
```batch
run_named_pipe.bat
```
This script will:
- Open a separate window for the server
- Start the client in the current window

#### Option 2: Manual Execution

**Terminal 1 - Start Server:**
```batch
named_pipe_server.exe
```

**Terminal 2 - Start Client:**
```batch
named_pipe_client.exe
```

**Expected Output:**

*Server Window:*
```
========================================
  Named Pipe (FIFO) Server
  Windows Inter-Process Communication
========================================

[SERVER] Creating named pipe: \\.\pipe\MyNamedPipe
[SERVER] Named pipe created successfully.
[SERVER] Waiting for client connection...

=== CLIENT CONNECTED ===

[SERVER] Sending welcome message to client...
  [SENT] Welcome to the Named Pipe Server! Server is ready.

[SERVER] Waiting for message from client...
  [RECEIVED] Hello from client! Client is connected and ready.

... (continues with more messages) ...
```

*Client Window:*
```
========================================
  Named Pipe (FIFO) Client
  Windows Inter-Process Communication
========================================

[CLIENT] Attempting to connect to named pipe: \\.\pipe\MyNamedPipe
[CLIENT] Waiting for server...
[CLIENT] Successfully connected to server!

=== CONNECTED TO SERVER ===

[CLIENT] Waiting for welcome message from server...
  [RECEIVED] Welcome to the Named Pipe Server! Server is ready.

[CLIENT] Sending message to server...
  [SENT] Hello from client! Client is connected and ready.

... (continues with more messages) ...
```

## Data Flow Diagrams

### Anonymous Pipe (Bidirectional)

```
┌─────────────────────────────────────────────────────────────┐
│                     PARENT PROCESS                           │
│  ┌──────────────┐                        ┌──────────────┐   │
│  │ Parent Read  │◄───────────────────────│ Parent Write │   │
│  │   Pipe       │     READ               │    Pipe      │   │
│  └──────────────┘                        └──────────────┘   │
│         │                                     │              │
│         │                                     │              │
└─────────┼─────────────────────────────────────┼──────────────┘
          │                                     │
          │     Two Anonymous Pipes             │
          │     (Bidirectional Channel)         │
          │                                     │
┌─────────┼─────────────────────────────────────┼──────────────┐
│         │                                     │              │
│  ┌──────▼──────┐                      ┌──────▼──────┐      │
│  │ Child Read  │                      │ Child Write │      │
│  │   Pipe      │                      │    Pipe     │      │
│  └─────────────┘                      └─────────────┘      │
│                                                             │
│                    CHILD PROCESS                            │
└─────────────────────────────────────────────────────────────┘

Data Flow:
  Parent → Parent Write Pipe → Child Read Pipe → Child
  Parent ← Parent Read Pipe ← Child Write Pipe ← Child
```

### Named Pipe (FIFO) - Server/Client

```
┌─────────────────────────────────────────────────────────────┐
│                    SERVER PROCESS                            │
│                                                              │
│  CreateNamedPipe("\\\\.\\pipe\\MyNamedPipe")               │
│         │                                                    │
│         ▼                                                    │
│  ┌──────────────────┐                                       │
│  │   Named Pipe     │                                       │
│  │  (Bidirectional) │                                       │
│  │                  │                                       │
│  │  Read  ◄───────┐ │                                       │
│  │  Write ────────► │                                       │
│  └──────────────────┘                                       │
│         ▲                                                    │
│         │                                                    │
│  ConnectNamedPipe() - Waits for client                      │
└─────────┼────────────────────────────────────────────────────┘
          │
          │     Named Pipe Communication Channel
          │     (\\\\.\\pipe\\MyNamedPipe)
          │
┌─────────┼────────────────────────────────────────────────────┐
│         │                                                    │
│         │                                                    │
│  CreateFile("\\\\.\\pipe\\MyNamedPipe")                     │
│         │                                                    │
│         ▼                                                    │
│  ┌──────────────────┐                                       │
│  │   Named Pipe     │                                       │
│  │  (Bidirectional) │                                       │
│  │                  │                                       │
│  │  Read  ◄───────┐ │                                       │
│  │  Write ────────► │                                       │
│  └──────────────────┘                                       │
│                                                              │
│                    CLIENT PROCESS                            │
└─────────────────────────────────────────────────────────────┘

Data Flow:
  Server → Named Pipe → Client (Write)
  Server ← Named Pipe ← Client (Read)
  (Bidirectional through same pipe handle)
```

## Technical Details

### Anonymous Pipes

**Key Windows API Functions:**
- `CreatePipe()` - Creates anonymous pipe pair
- `CreateProcess()` - Creates child process
- `ReadFile()` / `WriteFile()` - Data transfer
- `SetHandleInformation()` - Control handle inheritance

**Implementation Highlights:**
- Two separate pipes for bidirectional communication
- Parent-to-child: Parent writes → Child reads
- Child-to-parent: Child writes → Parent reads
- Proper handle management to prevent inheritance issues
- Process synchronization using `WaitForSingleObject()`

### Named Pipes

**Key Windows API Functions:**
- `CreateNamedPipe()` - Server creates named pipe
- `ConnectNamedPipe()` - Server waits for client connection
- `CreateFile()` - Client connects to existing named pipe
- `SetNamedPipeHandleState()` - Configure pipe read mode

**Implementation Highlights:**
- Persistent pipe name accessible system-wide
- Server can handle multiple sequential clients
- Retry logic for client connection attempts
- Message-mode pipes for structured data exchange
- Bidirectional communication through single pipe handle

## Visualization Suggestions (For Higher Credit)

### 1. GUI Visualization Tool
Create a Windows Forms or WPF application that:
- Visualizes pipe creation in real-time
- Shows data flow with animated arrows
- Displays process IDs and pipe handles
- Color-codes sent/received messages
- Shows timing information

### 2. Web-Based Visualization
- Use Node.js/Electron to create a real-time dashboard
- WebSocket communication with IPC programs
- D3.js for animated data flow diagrams
- Process tree visualization

### 3. Enhanced Logging
- Add timestamps to all messages
- Log file output for analysis
- Statistics (message count, bytes transferred, latency)
- Visual ASCII art showing current state

### 4. Multi-Client Support
- Server handling multiple simultaneous clients
- Thread pool implementation
- Client management and routing
- Broadcast capabilities

### 5. Performance Metrics
- Throughput measurement (messages/second)
- Latency analysis (round-trip time)
- Memory usage monitoring
- CPU utilization graphs

## Troubleshooting

### Common Issues

1. **"No compiler found"**
   - Install Visual Studio or MinGW-w64
   - Ensure compiler is in system PATH

2. **"Error creating pipe"**
   - Check administrator privileges (usually not required)
   - Verify no other process is using the named pipe name

3. **"Child process not found"**
   - Ensure `anonymous_pipe.exe` is in the current directory
   - The program spawns itself, so the executable must be accessible

4. **Named pipe connection fails**
   - Start the server before the client
   - Check that pipe name is correct: `\\.\pipe\MyNamedPipe`
   - Ensure server is running when client tries to connect

5. **Permission denied errors**
   - Run Command Prompt as Administrator if needed
   - Check Windows Firewall settings

## Extensions for Higher Credit

1. **Multi-process communication** - Chain multiple processes
2. **Error recovery** - Automatic reconnection and retry logic
3. **Data serialization** - Send structured data (structs, objects)
4. **Security** - Implement authentication and encryption
5. **Performance optimization** - Buffering, async I/O
6. **Cross-platform compatibility** - Linux/Unix port using `pipe()` and `mkfifo()`

## Code Quality Features

- ✅ Comprehensive error handling
- ✅ Clear, descriptive variable names
- ✅ Extensive comments and documentation
- ✅ Structured, readable code organization
- ✅ Proper resource cleanup (handle closing)
- ✅ Process synchronization
- ✅ Visual output with formatting

## Author Information

**Course:** Operating Systems  
**Project:** Visual Implementation of Inter-Process Communication  
**Platform:** Windows  
**Language:** C (Windows API)

## License

This project is for educational purposes.

## References

- Microsoft Windows API Documentation
- Windows Named Pipes: https://docs.microsoft.com/en-us/windows/win32/ipc/named-pipes
- Windows Anonymous Pipes: https://docs.microsoft.com/en-us/windows/win32/ipc/anonymous-pipes
- CreateProcess API: https://docs.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createprocessa

---

**Last Updated:** 2024  
**Version:** 1.0

