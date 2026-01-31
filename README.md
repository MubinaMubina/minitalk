*This project has been created as part of the 42 curriculum by mmubina.*

# Minitalk

## Description

Minitalk is a small data exchange program that enables communication between a client and a server using only UNIX signals (`SIGUSR1` and `SIGUSR2`). The project demonstrates low-level inter-process communication (IPC) without using traditional methods like pipes, sockets, or message queues.

The program converts messages into binary representation and transmits them bit-by-bit through signals. The server reconstructs the original message and displays it in real-time. This project emphasizes understanding signal handling, timing constraints, and efficient data transmission under strict performance requirements.

## Instructions

### Compilation

```bash
make
```

This will compile both the `client` and `server` executables and automatically build the required `libft` library.

To clean object files:
```bash
make clean
```

To remove all compiled files:
```bash
make fclean
```

To recompile everything:
```bash
make re
```

### Execution

**Start the server first (in Terminal 1):**
```bash
./server
```

The server will print its PID, for example:
```
12345
```

**Send a message from the client (in Terminal 2):**
```bash
./client <server_pid> "<message>"
```

Example:
```bash
./client 12345 "Hello World"
```

The message will appear on the server terminal.

### Requirements

- GCC or Clang compiler with `-Wall -Wextra -Werror` flags
- UNIX/Linux operating system
- libft library (included in the project)

## Technical Details

### How It Works

1. **Signal-Based Communication**: The client converts each character into 8 bits and sends each bit as a signal:
   - `SIGUSR1` represents bit 0
   - `SIGUSR2` represents bit 1

2. **Acknowledgment Mechanism**: The server acknowledges each received bit with a `SIGUSR1` signal, allowing the client to synchronize and send the next bit.

3. **Character Reconstruction**: The server accumulates 8 bits, reconstructs the character, and displays it immediately.

4. **Null Terminator**: The client sends a null byte (`\0`) at the end to signal message completion.

### Performance

- The program must display 100 characters in under 1 second
- Uses `usleep()` for precise timing between signal transmissions
- Handles multiple sequential clients without server restart

### Key Features

-  Efficient bit-level communication using signals
-  Real-time message display with no buffering delays
-  Support for multiple clients
-  Proper error handling and validation
-  No memory leaks
-  Single global variable per program (justified by signal handler    requirements)
-  Compliant with 42 Norm coding standards

## Testing

### Basic Tests

```bash
# Simple message
./client <PID> "Hello World"

# Numbers and special characters
./client <PID> "1234567890!@#$%^&*()_+-=[]{}|;:',.<>?/"

# Speed test (100 characters should complete in < 1 second)
time ./client <PID> "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
```

### Multiple Clients

```bash
# Terminal 2
./client <PID> "Message 1" &

# Terminal 3
./client <PID> "Message 2" &

# Terminal 4
./client <PID> "Message 3" &
```

All messages will be received and displayed correctly in order.

## Resources

### UNIX Signals Documentation
- [Signal Handling in C - GeeksforGeeks](https://www.geeksforgeeks.org/signals-c-language/)
- [Man Page: signal(7)](https://man7.org/linux/man-pages/man7/signal.7.html)
- [Man Page: sigaction(2)](https://man7.org/linux/man-pages/man2/sigaction.2.html)

### Process Communication
- [Inter-Process Communication (IPC)](https://www.geeksforgeeks.org/introduction-of-inter-process-communication-ipc/)
- [POSIX Signals Overview](https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/signal.h.html)

### 42 Norm
- [42 Norm Documentation](https://github.com/42School/norminette)

## AI Usage

AI was used to:
- **Code structure and organization**: Generated initial function templates and helped organize the signal handling logic
- **Testing strategies**: Suggested comprehensive test cases for various character types and message lengths
- **Documentation**: Assisted in writing clear and concise README and code comments
- **Debugging**: Provided guidance on common signal handling pitfalls and timing issues

All AI-generated code was thoroughly reviewed, tested, and modified to ensure compliance with project requirements and the 42 Norm. Full understanding of the signal-based communication mechanism was maintained throughout the implementation.

### Server Acknowledgment
The server sends a `SIGUSR1` acknowledgment signal to the client after receiving each bit, enabling synchronization and ensuring reliable delivery.
s

---

**Author**: mmubina  
**Created**: January 2026  
