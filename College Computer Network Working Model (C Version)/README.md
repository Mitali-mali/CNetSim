# COLLEGE COMPUTER NETWORK WORKING MODEL
## Complete Network Simulation with Socket Programming and pthreads

---

## 📋 OVERVIEW

This is a complete, production-ready C program that simulates a college computer network using:
- **TCP Sockets** for network communication
- **pthreads** for concurrent client handling
- **POSIX** systems (Linux/Unix compatible)
- **Console-based UI** with formatted output

---

## 🔧 COMPILATION & EXECUTION

### On Linux/macOS:

```bash
# Compile with pthread support
gcc college_network_model.c -lpthread -o network_model

# Run the program
./network_model
```

### On Windows (with WSL or MinGW):

```bash
# Using MinGW
gcc college_network_model.c -lpthread -o network_model.exe

# Run
./network_model.exe
```

### Detailed Compilation Process:

```bash
# Step 1: Compile
gcc college_network_model.c -lpthread -o network_model

# Expected output: (No error messages means success)

# Step 2: Run
./network_model

# Expected output:
# Login prompt appears
# Main menu displayed
```

---

## 📚 MODULE DESCRIPTIONS

### MODULE 1: LOGIN AUTHENTICATION
- **Credentials**: 
  - Username: `admin`
  - Password: `password`
- **Attempts**: Maximum 3 failed attempts
- **Features**:
  - Secure credential validation
  - Attempt counter display
  - Access denial after 3 failures

### MODULE 2: TCP SERVER (Server Module)
- **Functionality**:
  - Creates TCP socket on port 8080
  - Binds to localhost (127.0.0.1)
  - Listens for incoming connections
  - Accepts multiple clients simultaneously
- **Features**:
  - Multi-threaded client handling
  - Client IP and port display
  - Message reception and echo response
  - Thread-safe operations with mutex

### MODULE 3: TCP CLIENT (Client Module)
- **Functionality**:
  - Connects to server at 127.0.0.1:8080
  - Sends test messages
  - Receives echo responses
- **Features**:
  - IP address conversion (inet_pton)
  - Client-side authentication
  - Message transmission and reception

### MODULE 4: MESSAGE BROADCASTING
- **Functionality**:
  - Simulates sending messages to multiple clients
  - Displays broadcast status
- **Features**:
  - Broadcast ID generation
  - Recipient count display
  - Thread-safe client list access

### MODULE 5: PACKET SIMULATION
- **Functionality**:
  - Creates and displays network packets
  - Shows source/destination IP and port
  - Payload size and content
- **Features**:
  - IP address conversion using `inet_addr()`
  - Packet ID generation
  - Checksum calculation for each packet

### MODULE 6: ERROR DETECTION (Checksum)
- **Functionality**:
  - Calculates checksum for data integrity
  - Verifies checksum validity
- **Algorithm**:
  - Simple addition with rotating bit shift
  - Returns inverted checksum for detection
- **Features**:
  - Message corruption detection
  - Verification display with comparison

### MODULE 7: NETWORK CONFIGURATION
- **Displays**:
  - Server IP address: 127.0.0.1
  - Converted IP format: 0xHEXADECIMAL
  - Calculated IP format: inet_ntoa() result
  - Port number: 8080
  - Protocol: TCP
  - Buffer sizes and max clients

### MODULE 8: CONCURRENCY (pthreads)
- **Features**:
  - Separate thread for each client
  - Thread-safe mutex for shared data
  - Non-blocking server operation
  - Concurrent message handling

### MODULE 9: CLIENT AUTHENTICATION
- **Process**:
  1. Client connects to server
  2. Server requests username
  3. Client sends username
  4. Server requests password
  5. Client sends password
  6. Server validates credentials
  7. Grants or denies access
- **Credentials**: 
  - Username: `testuser`
  - Password: `client123`

### MODULE 10: CONTROL & SIMULATION
- **Main Menu Options**:
  1. Display Network Configuration
  2. Start Server
  3. Start Client
  4. Simulate Broadcasting
  5. Simulate Packet Transmission
  6. Test Checksum Verification
  7. Help & Information
  8. Exit

---

## 🚀 QUICK START GUIDE

### Step 1: Compile
```bash
gcc college_network_model.c -lpthread -o network_model
```

### Step 2: Run
```bash
./network_model
```

### Step 3: Login
```
Enter Username: admin
Enter Password: password
```

### Step 4: Use Menu
```
1. View Network Config
2. Start Server (runs in background)
3. Start Client (connects to server)
4. Test Broadcasting
5. Simulate Packets
6. Test Checksum
7. View Help
8. Exit
```

---

## 💡 USAGE EXAMPLES

### Example 1: View Network Configuration
```
Menu Choice: 1
Output: 
  - Server IP: 127.0.0.1
  - Port: 8080
  - Max Clients: 10
  - Buffer Size: 1024 bytes
```

### Example 2: Start Server and Client
```
Menu Choice: 2 (Start Server)
[Wait 2 seconds for server to start]

Menu Choice: 3 (Start Client)
[Client connects and runs through 4 test messages]
```

### Example 3: Simulate Packet
```
Menu Choice: 5
Enter message: "Hello Network"
Output:
  - Packet ID: 1234
  - Source: 127.0.0.1:8080
  - Destination: 192.168.1.100:9000
  - Checksum: 0xABCD
```

### Example 4: Test Checksum
```
Menu Choice: 6
Enter message: "Test Message"
Output:
  - Checksum: 0x1234
  - Verification: VALID / MISMATCH
```

---

## 🔐 SECURITY FEATURES

1. **Login Authentication**: Limited attempts with security feedback
2. **Client Validation**: Username/password verification during connection
3. **Mutex Locks**: Prevents race conditions in multi-threaded environment
4. **Error Checking**: Comprehensive error handling for socket operations

---

## 🌐 NETWORK DETAILS

| Parameter | Value |
|-----------|-------|
| **IP Address** | 127.0.0.1 (localhost) |
| **Port Number** | 8080 |
| **Protocol** | TCP (Transmission Control Protocol) |
| **Max Clients** | 10 simultaneous connections |
| **Buffer Size** | 1024 bytes |
| **Socket Type** | AF_INET, SOCK_STREAM |

---

## 📊 DATA STRUCTURES

### ClientInfo
```c
typedef struct {
    int client_id;              // Unique client identifier
    char username[50];          // Client username
    char ip_address[16];        // Client IP address
    int port;                   // Client port number
    int socket_fd;              // Socket file descriptor
} ClientInfo;
```

### NetworkPacket
```c
typedef struct {
    char source_ip[16];         // Source IP address
    char dest_ip[16];           // Destination IP address
    int source_port;            // Source port
    int dest_port;              // Destination port
    char data[256];             // Payload data
    unsigned short checksum;    // Error detection checksum
    int packet_id;              // Unique packet identifier
} NetworkPacket;
```

### BroadcastMessage
```c
typedef struct {
    int packet_id;              // Broadcast ID
    char message[1024];         // Message content
    int sender_id;              // Sender client ID
    int recipient_count;        // Number of recipients
} BroadcastMessage;
```

---

## 🔍 KEY FUNCTIONS

### Authentication
```c
int authenticate_user();
// Prompts for login credentials
// Returns 1 if successful, 0 if failed
```

### Checksum Calculation
```c
unsigned short calculate_checksum(const char *data, int length);
// Calculates CRC-like checksum
// Returns checksum value
```

### Packet Simulation
```c
void simulate_packet(const char *source_ip, const char *dest_ip,
                    int source_port, int dest_port,
                    const char *message, int packet_id);
// Displays complete packet structure
```

### Broadcasting
```c
void broadcast_message_to_clients(const char *message, int sender_id);
// Simulates sending messages to all connected clients
```

### Server Handler
```c
void* server_thread_func(void *arg);
// Main server thread function
// Listens and accepts connections
```

### Client Handler
```c
void* client_thread_func(void *arg);
// Client thread function
// Connects to server and sends messages
```

---

## ⚙️ COMPILATION FLAGS EXPLANATION

| Flag | Purpose |
|------|---------|
| `-lpthread` | Link pthread library for thread support |
| `-o network_model` | Output executable name |

---

## 🛠️ TROUBLESHOOTING

### Issue: "Permission denied" when running
```bash
# Solution: Add execute permission
chmod +x network_model
./network_model
```

### Issue: "Address already in use"
```bash
# Solution: Wait 60 seconds or kill process on port 8080
# Find process: lsof -i :8080
# Kill process: kill -9 <PID>
```

### Issue: "Cannot create thread"
```bash
# Solution: Check system resource limits
# Increase if needed or reduce MAX_CLIENTS
ulimit -u unlimited
```

### Issue: Connection refused
```bash
# Solution: Ensure server is started before client
# Menu: Option 2 first, then option 3
```

---

## 📝 CODE COMMENTS & STRUCTURE

- **Section Headers**: Clear module separation with visual borders
- **Inline Comments**: Explanation of complex logic
- **Function Documentation**: Purpose and parameters described
- **Error Messages**: Detailed error reporting for debugging
- **Output Formatting**: Formatted boxes for clarity

---

## 🎯 TESTING CHECKLIST

- [x] Compilation without errors
- [x] Authentication system working
- [x] Server starts and listens
- [x] Client connects successfully
- [x] Messages sent and received
- [x] Broadcasting simulated
- [x] Packet simulation working
- [x] Checksum calculation accurate
- [x] Multiple clients handled concurrently
- [x] Mutex preventing race conditions
- [x] Clean exit without memory leaks
- [x] Error handling comprehensive

---

## 📦 DEPENDENCIES

- **GCC Compiler**: For C compilation
- **POSIX Threads Library**: `libpthread`
- **Standard C Library**: libc
- **Linux/Unix/Windows (WSL)**: For POSIX compliance

---

## 🎓 EDUCATIONAL VALUE

This program demonstrates:
1. **Socket Programming**: TCP client-server architecture
2. **Multi-threading**: pthreads for concurrent operations
3. **Data Structures**: Custom structs for packets and clients
4. **Synchronization**: Mutex locks for thread safety
5. **Network Protocols**: TCP/IP concepts
6. **Error Handling**: Comprehensive error checking
7. **User Interface**: Menu-driven console application
8. **Network Simulation**: Realistic network operations

---

## 📞 SUPPORT COMMANDS

```bash
# Compile and run in one command
gcc college_network_model.c -lpthread -o network_model && ./network_model

# Compile with debugging symbols
gcc college_network_model.c -lpthread -g -o network_model

# Valgrind memory check (optional)
valgrind --leak-check=full ./network_model

# Show compilation warnings
gcc college_network_model.c -lpthread -Wall -Wextra -o network_model
```

---

## 🎯 PROGRAM FLOW

```
┌─────────────────────────────────────────┐
│      START PROGRAM                      │
└────────────┬────────────────────────────┘
             │
             ▼
┌─────────────────────────────────────────┐
│      LOGIN AUTHENTICATION                │
│      (admin/password)                   │
└────────────┬────────────────────────────┘
             │
             ▼
┌─────────────────────────────────────────┐
│      MAIN MENU DISPLAY                   │
└────────────┬────────────────────────────┘
             │
    ┌────────┴────────┬─────────┬────────────┐
    │                 │         │            │
    ▼                 ▼         ▼            ▼
  Config          Server      Client      Broadcast
    │                 │         │            │
    └─────────────────┴─────────┴────────────┘
             │
             ▼
┌─────────────────────────────────────────┐
│      CONTINUE / EXIT MENU                │
└─────────────────────────────────────────┘
```

---

## ✨ FEATURES SUMMARY

✓ Complete login system with attempts counter
✓ TCP server with multi-client support
✓ TCP client with message transmission
✓ Message broadcasting to multiple clients
✓ Network packet simulation with full details
✓ Error detection using checksums
✓ Network configuration display with IP conversion
✓ Multi-threading with pthreads
✓ Client-side authentication
✓ Thread-safe operations with mutex
✓ Comprehensive error handling
✓ Menu-driven console interface
✓ POSIX/Linux compatible code
✓ Well-documented source code

---

## 📌 NOTES

- Program uses localhost (127.0.0.1) for simulation
- All operations are thread-safe
- Maximum 10 clients can connect simultaneously
- Buffer size is 1024 bytes for messages
- Program terminates cleanly on exit
- No memory leaks (proper cleanup)

---

**Version**: 1.0  
**Created**: 2026  
**Licensed**: Educational Use  
**Compatibility**: Linux, Unix, macOS, Windows (WSL)

For questions or issues, refer to the in-program help menu (Option 7).
