# Grading Rubric: Visual Implementation of Inter-Process Communication

## Project Overview
This rubric evaluates the implementation of Inter-Process Communication (IPC) using pipes on Windows, including both anonymous pipes and named pipes (FIFO).

**Total Points: 100**

---

## 1. Anonymous Pipes Implementation (30 points)

### Correct Implementation (20 points)
- **Full Credit (20 pts):** 
  - Successfully creates anonymous pipes using `CreatePipe()`
  - Implements bidirectional communication (parent ↔ child)
  - Proper parent-child process creation using `CreateProcess()`
  - Correct handle inheritance and security attributes
  - Program compiles without errors and runs successfully

- **Partial Credit (10-15 pts):**
  - Basic implementation but unidirectional only
  - Minor issues with handle management
  - Some compilation warnings

- **No Credit (0 pts):**
  - Does not compile
  - Major implementation errors
  - No bidirectional communication

### Code Quality (10 points)
- **Full Credit (10 pts):**
  - Clean, well-organized code structure
  - Proper error handling throughout
  - Meaningful variable and function names
  - Adequate comments explaining logic

- **Partial Credit (5-7 pts):**
  - Code works but lacks error handling
  - Minimal comments
  - Unclear variable names

- **No Credit (0 pts):**
  - Poorly structured code
  - No error handling
  - No comments

---

## 2. Named Pipes (FIFO) Implementation (30 points)

### Server Implementation (15 points)
- **Full Credit (15 pts):**
  - Correctly creates named pipe using `CreateNamedPipe()`
  - Properly waits for client connection with `ConnectNamedPipe()`
  - Handles bidirectional communication
  - Correctly closes handles and cleans up resources

- **Partial Credit (8-12 pts):**
  - Basic server implementation but missing features
  - Minor connection handling issues
  - Some resource leaks

- **No Credit (0 pts):**
  - Server does not work
  - No named pipe creation
  - Major errors

### Client Implementation (15 points)
- **Full Credit (15 pts):**
  - Correctly connects to named pipe using `CreateFile()`
  - Implements retry logic for connection attempts
  - Handles bidirectional communication
  - Properly sets pipe read mode
  - Correctly closes handles

- **Partial Credit (8-12 pts):**
  - Basic client implementation
  - Missing retry logic
  - Connection issues

- **No Credit (0 pts):**
  - Client does not work
  - Cannot connect to server

---

## 3. Compilation and Execution (15 points)

### Compilation (10 points)
- **Full Credit (10 pts):**
  - Code compiles without errors or warnings
  - Works with standard Windows C compilers (MSVC/MinGW)
  - Provided compilation scripts work correctly

- **Partial Credit (5-7 pts):**
  - Compiles with warnings
  - Requires manual compilation steps
  - Minor compatibility issues

- **No Credit (0 pts):**
  - Does not compile
  - Multiple compilation errors

### Execution and Testing (5 points)
- **Full Credit (5 pts):**
  - All programs execute successfully
  - Anonymous pipe demo runs correctly
  - Named pipe server and client communicate properly
  - Expected output matches documented behavior

- **Partial Credit (2-3 pts):**
  - Programs run but with minor issues
  - Output differs slightly from expected

- **No Credit (0 pts):**
  - Programs crash or fail to execute
  - No communication between processes

---

## 4. Documentation (15 points)

### README File (10 points)
- **Full Credit (10 pts):**
  - Clear project overview and structure
  - Detailed compilation instructions
  - Step-by-step execution instructions
  - Expected output examples
  - Data flow diagrams (ASCII art)
  - Troubleshooting section

- **Partial Credit (5-7 pts):**
  - Basic documentation
  - Missing some sections
  - Unclear instructions

- **No Credit (0 pts):**
  - No README
  - Minimal or no documentation

### Code Comments (5 points)
- **Full Credit (5 pts):**
  - Comprehensive comments explaining key functions
  - Inline comments for complex logic
  - Header comments describing purpose

- **Partial Credit (2-3 pts):**
  - Some comments but incomplete
  - Comments are unclear

- **No Credit (0 pts):**
  - No code comments
  - Comments are incorrect or misleading

---

## 5. Visual Presentation and Diagrams (10 points)

### Data Flow Diagrams (5 points)
- **Full Credit (5 pts):**
  - Clear ASCII diagrams showing:
    - Anonymous pipe data flow (parent ↔ child)
    - Named pipe data flow (server ↔ client)
  - Diagrams accurately represent implementation
  - Professional presentation

- **Partial Credit (2-3 pts):**
  - Diagrams present but unclear or incomplete
  - Some inaccuracies

- **No Credit (0 pts):**
  - No diagrams
  - Diagrams do not match implementation

### Output Formatting (5 points)
- **Full Credit (5 pts):**
  - Well-formatted console output
  - Clear labels for sent/received messages
  - Process IDs displayed
  - Easy to understand output flow

- **Partial Credit (2-3 pts):**
  - Basic output formatting
  - Some unclear labeling

- **No Credit (0 pts):**
  - Poor output formatting
  - Confusing or unclear output

---

## Bonus Points (Extra Credit: up to 10 points)

### Advanced Features (Up to 10 points)
- **GUI Visualization (+5 pts):**
  - Graphical user interface showing data flow
  - Real-time visualization of messages
  - Process tree display

- **Performance Metrics (+3 pts):**
  - Timing information
  - Throughput measurements
  - Latency analysis

- **Error Recovery (+2 pts):**
  - Automatic reconnection
  - Robust error handling
  - Retry mechanisms beyond basic implementation

- **Multi-Client Support (+3 pts):**
  - Server handles multiple clients
  - Thread-based implementation
  - Client management

- **Cross-Platform Compatibility (+2 pts):**
  - Works on both Windows and Linux/Unix
  - Conditional compilation for different platforms

**Note:** Bonus points are awarded for working, well-documented features that go beyond basic requirements.

---

## Grading Scale

| Points Range | Letter Grade |
|-------------|--------------|
| 90-100      | A            |
| 80-89       | B            |
| 70-79       | C            |
| 60-69       | D            |
| 0-59        | F            |

---

## Submission Requirements

1. **Source Code Files:**
   - `anonymous_pipe.c`
   - `named_pipe_server.c`
   - `named_pipe_client.c`

2. **Documentation:**
   - `README.md` with complete instructions
   - Code comments in all source files

3. **Compilation Support:**
   - Compilation script or Makefile
   - Clear compilation instructions

4. **Testing:**
   - Programs should compile and run on Windows
   - Demonstrate both anonymous and named pipe communication

---

## Common Deductions

- **Compilation Errors:** -5 to -10 points depending on severity
- **Runtime Errors:** -5 points per unresolved error
- **Missing Error Handling:** -3 points
- **Resource Leaks:** -2 points (unclosed handles)
- **Poor Code Style:** -2 to -5 points
- **Missing Documentation:** -5 to -10 points
- **Late Submission:** Per course policy

---

## Evaluation Criteria Summary

| Criteria | Weight | Key Requirements |
|----------|--------|------------------|
| Anonymous Pipes | 30% | Bidirectional, parent-child, correct API usage |
| Named Pipes | 30% | Server-client, connection handling, bidirectional |
| Compilation/Execution | 15% | No errors, works correctly, testable |
| Documentation | 15% | Complete README, diagrams, comments |
| Visual Presentation | 10% | Diagrams, formatted output |
| Bonus | +10% | Advanced features, extra credit |

---

## Notes for Graders

1. Test compilation on a clean Windows system (no project-specific dependencies)
2. Verify bidirectional communication works in both directions
3. Check that all handles are properly closed (no resource leaks)
4. Confirm that named pipe server waits for client before proceeding
5. Verify expected output matches documentation
6. Award bonus points only for working, documented features

---

**Grading Rubric Version:** 1.0  
**Last Updated:** 2024

