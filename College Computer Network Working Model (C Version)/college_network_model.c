/*
 * =====================================================================
 * COLLEGE COMPUTER NETWORK WORKING MODEL
 * =====================================================================
 * A complete network simulation using TCP sockets and pthreads
 * Features: Login, Server/Client, Broadcasting, Packet Simulation,
 *          Error Detection, Authentication, Concurrency
 * =====================================================================
 * Compile: gcc college_network_model.c -lpthread -o network_model
 * Run:     ./network_model
 * =====================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <signal.h>
#include <time.h>

/* =====================================================================
 * DEFINES AND CONSTANTS
 * ===================================================================== */
#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024
#define MAX_ATTEMPTS 3
#define MAX_BROADCAST_CLIENTS 5
#define MAX_PACKET_SIZE 256

/* =====================================================================
 * GLOBAL VARIABLES AND STRUCTURES
 * ===================================================================== */
typedef struct {
    int client_id;
    char username[50];
    char ip_address[16];
    int port;
    int socket_fd;
} ClientInfo;

typedef struct {
    char source_ip[16];
    char dest_ip[16];
    int source_port;
    int dest_port;
    char data[MAX_PACKET_SIZE];
    unsigned short checksum;
    int packet_id;
} NetworkPacket;

typedef struct {
    int packet_id;
    char message[BUFFER_SIZE];
    int sender_id;
    int recipient_count;
} BroadcastMessage;

/* Global variables */
int server_socket = 0;
int client_count = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
ClientInfo connected_clients[MAX_CLIENTS];
int server_running = 1;

/* =====================================================================
 * MODULE 1: LOGIN AUTHENTICATION
 * ===================================================================== */
int authenticate_user() {
    char username[50];
    char password[50];
    int attempts = 0;
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║         COLLEGE COMPUTER NETWORK - LOGIN PORTAL            ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    while (attempts < MAX_ATTEMPTS) {
        printf("Attempt %d of %d\n", attempts + 1, MAX_ATTEMPTS);
        printf("Enter Username: ");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = 0;
        
        printf("Enter Password: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = 0;
        
        /* Validate credentials - simple example */
        if (strcmp(username, "admin") == 0 && strcmp(password, "password") == 0) {
            printf("\n✓ Authentication Successful!\n");
            printf("✓ Welcome, %s!\n\n", username);
            return 1;
        } else {
            attempts++;
            if (attempts < MAX_ATTEMPTS) {
                printf("✗ Invalid credentials. Remaining attempts: %d\n\n", 
                       MAX_ATTEMPTS - attempts);
            }
        }
    }
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                    ACCESS DENIED                           ║\n");
    printf("║         Maximum login attempts exceeded (3/3)              ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    return 0;
}

/* =====================================================================
 * MODULE 5: ERROR DETECTION - CHECKSUM CALCULATION
 * ===================================================================== */
unsigned short calculate_checksum(const char *data, int length) {
    unsigned short checksum = 0;
    int i;
    
    for (i = 0; i < length; i++) {
        checksum += (unsigned char)data[i];
        checksum = (checksum << 1) | (checksum >> 15);
    }
    
    return ~checksum;
}

void verify_checksum(const char *data, int length, unsigned short expected) {
    unsigned short calculated = calculate_checksum(data, length);
    
    printf("   [Checksum Verification]\n");
    printf("   Expected:   0x%04X\n", expected);
    printf("   Calculated: 0x%04X\n", calculated);
    
    if (calculated == expected) {
        printf("   ✓ Checksum VALID - No data corruption\n");
    } else {
        printf("   ✗ Checksum MISMATCH - Data may be corrupted\n");
    }
}

/* =====================================================================
 * MODULE 4: PACKET SIMULATION
 * ===================================================================== */
void simulate_packet(const char *source_ip, const char *dest_ip,
                    int source_port, int dest_port,
                    const char *message, int packet_id) {
    NetworkPacket packet;
    
    strncpy(packet.source_ip, source_ip, sizeof(packet.source_ip) - 1);
    strncpy(packet.dest_ip, dest_ip, sizeof(packet.dest_ip) - 1);
    strncpy(packet.data, message, sizeof(packet.data) - 1);
    
    packet.source_port = source_port;
    packet.dest_port = dest_port;
    packet.packet_id = packet_id;
    packet.checksum = calculate_checksum(message, strlen(message));
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                   PACKET SIMULATION                        ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Packet ID:        %d\n", packet.packet_id);
    printf("║ Source IP:        %s:%d\n", packet.source_ip, packet.source_port);
    printf("║ Destination IP:   %s:%d\n", packet.dest_ip, packet.dest_port);
    printf("║ Data Payload:     %s\n", packet.data);
    printf("║ Packet Size:      %lu bytes\n", strlen(packet.data));
    printf("║ Checksum:         0x%04X\n", packet.checksum);
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    verify_checksum(message, strlen(message), packet.checksum);
    printf("\n");
}

/* =====================================================================
 * MODULE 3: MESSAGE BROADCASTING
 * ===================================================================== */
void broadcast_message_to_clients(const char *message, int sender_id) {
    BroadcastMessage broadcast;
    int recipients = 0;
    
    broadcast.packet_id = rand() % 10000;
    strncpy(broadcast.message, message, sizeof(broadcast.message) - 1);
    broadcast.sender_id = sender_id;
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║              MESSAGE BROADCASTING MODULE                   ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Broadcast ID:     %d\n", broadcast.packet_id);
    printf("║ Message:          %s\n", broadcast.message);
    printf("║ Sent by Client:   %d\n", sender_id);
    printf("║\n");
    
    pthread_mutex_lock(&lock);
    
    for (int i = 0; i < client_count; i++) {
        if (connected_clients[i].client_id != sender_id) {
            recipients++;
            printf("║ [%d] Broadcasting to %s (%s:%d)\n", 
                   recipients,
                   connected_clients[i].username,
                   connected_clients[i].ip_address,
                   connected_clients[i].port);
        }
    }
    
    pthread_mutex_unlock(&lock);
    
    broadcast.recipient_count = recipients;
    printf("║\n");
    printf("║ Total Recipients: %d\n", recipients);
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
}

/* =====================================================================
 * MODULE 6: NETWORK CONFIGURATION DISPLAY
 * ===================================================================== */
void display_network_configuration() {
    struct in_addr addr;
    inet_aton(SERVER_IP, &addr);
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║           NETWORK CONFIGURATION DISPLAY                   ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Server IP Address:    %s\n", SERVER_IP);
    printf("║ IP Address (hex):     0x%08X\n", addr.s_addr);
    printf("║ IP Address (calc):    %s\n", inet_ntoa(addr));
    printf("║ Port Number:          %d\n", PORT);
    printf("║ Protocol:             TCP (Transmission Control Protocol)\n");
    printf("║ Max Connected Clients: %d\n", MAX_CLIENTS);
    printf("║ Buffer Size:          %d bytes\n", BUFFER_SIZE);
    printf("║ Environment:          POSIX/Linux Compatible\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
}

/* =====================================================================
 * MODULE 1: SERVER FUNCTIONS
 * ===================================================================== */
void* handle_client(void *arg) {
    ClientInfo *client = (ClientInfo *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    
    printf("\n[SERVER] Client %d connected: %s:%d\n",
           client->client_id, client->ip_address, client->port);
    
    /* Client Authentication */
    printf("[SERVER] Requesting client authentication...\n");
    send(client->socket_fd, "ENTER_USERNAME:", strlen("ENTER_USERNAME:"), 0);
    
    bytes_received = recv(client->socket_fd, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        strncpy(client->username, buffer, sizeof(client->username) - 1);
        printf("[SERVER] Client %d username: %s\n", client->client_id, client->username);
    }
    
    send(client->socket_fd, "ENTER_PASSWORD:", strlen("ENTER_PASSWORD:"), 0);
    
    char password[50];
    bytes_received = recv(client->socket_fd, password, BUFFER_SIZE - 1, 0);
    if (bytes_received > 0) {
        password[bytes_received] = '\0';
        
        if (strcmp(password, "client123") == 0) {
            send(client->socket_fd, "AUTH_SUCCESS", strlen("AUTH_SUCCESS"), 0);
            printf("[SERVER] Client %d authenticated successfully!\n", client->client_id);
        } else {
            send(client->socket_fd, "AUTH_FAILED", strlen("AUTH_FAILED"), 0);
            printf("[SERVER] Client %d authentication failed!\n", client->client_id);
            close(client->socket_fd);
            free(client);
            return NULL;
        }
    }
    
    /* Receive and send messages */
    while (bytes_received = recv(client->socket_fd, buffer, BUFFER_SIZE - 1, 0) > 0) {
        buffer[bytes_received] = '\0';
        
        printf("[SERVER] Received from Client %d: %s\n", client->client_id, buffer);
        
        /* Simulate packet */
        simulate_packet(client->ip_address, SERVER_IP, client->port, PORT, buffer, rand() % 10000);
        
        /* Echo back to client */
        char response[BUFFER_SIZE];
        snprintf(response, sizeof(response), "[ECHO] %s", buffer);
        send(client->socket_fd, response, strlen(response), 0);
        
        printf("[SERVER] Response sent to Client %d\n\n", client->client_id);
    }
    
    printf("[SERVER] Client %d disconnected\n", client->client_id);
    close(client->socket_fd);
    
    pthread_mutex_lock(&lock);
    client_count--;
    pthread_mutex_unlock(&lock);
    
    free(client);
    return NULL;
}

void* server_thread_func(void *arg) {
    struct sockaddr_in server_addr, client_addr;
    int client_socket;
    socklen_t client_addr_len = sizeof(client_addr);
    pthread_t thread_id;
    
    /* Create socket */
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("[SERVER] Socket creation failed");
        return NULL;
    }
    
    /* Set socket options for address reuse */
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    /* Prepare address structure */
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(PORT);
    
    /* Bind socket */
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("[SERVER] Bind failed");
        close(server_socket);
        return NULL;
    }
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                  SERVER MODULE (TCP)                       ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ ✓ Socket created successfully\n");
    printf("║ ✓ Bound to IP: %s\n", SERVER_IP);
    printf("║ ✓ Listening on Port: %d\n", PORT);
    printf("║ Waiting for client connections...\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    /* Listen for connections */
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("[SERVER] Listen failed");
        close(server_socket);
        return NULL;
    }
    
    /* Accept incoming connections */
    while (server_running && client_count < MAX_CLIENTS) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr,
                              &client_addr_len);
        
        if (client_socket == -1) {
            if (server_running) {
                perror("[SERVER] Accept failed");
            }
            break;
        }
        
        /* Create client info structure */
        ClientInfo *client = malloc(sizeof(ClientInfo));
        if (client == NULL) {
            perror("[SERVER] Memory allocation failed");
            close(client_socket);
            continue;
        }
        
        pthread_mutex_lock(&lock);
        client->client_id = ++client_count;
        pthread_mutex_unlock(&lock);
        
        client->socket_fd = client_socket;
        strcpy(client->ip_address, inet_ntoa(client_addr.sin_addr));
        client->port = ntohs(client_addr.sin_port);
        
        printf("\n[SERVER] New connection - Client ID: %d\n", client->client_id);
        printf("[SERVER] Client IP: %s\n", client->ip_address);
        printf("[SERVER] Client Port: %d\n\n", client->port);
        
        /* Create thread for client */
        if (pthread_create(&thread_id, NULL, handle_client, client) != 0) {
            perror("[SERVER] Thread creation failed");
            close(client_socket);
            free(client);
        } else {
            pthread_detach(thread_id);
        }
    }
    
    close(server_socket);
    return NULL;
}

/* =====================================================================
 * MODULE 2: CLIENT FUNCTIONS
 * ===================================================================== */
void* client_thread_func(void *arg) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    int valread;
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                   CLIENT MODULE (TCP)                      ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    
    /* Create socket */
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("[CLIENT] Socket creation error");
        return NULL;
    }
    printf("║ ✓ Socket created successfully\n");
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    
    /* Convert IP address */
    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        perror("[CLIENT] Invalid address/ Address not supported");
        close(sock);
        return NULL;
    }
    printf("║ ✓ IP Address converted: %s\n", SERVER_IP);
    
    /* Connect to server */
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("[CLIENT] Connection Failed");
        close(sock);
        printf("║ ✗ Could not connect to server\n");
        printf("╚════════════════════════════════════════════════════════════╝\n\n");
        return NULL;
    }
    
    printf("║ ✓ Connected to Server: %s:%d\n", SERVER_IP, PORT);
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    /* Client Authentication */
    printf("[CLIENT] Receiving authentication request...\n");
    valread = recv(sock, buffer, BUFFER_SIZE - 1, 0);
    if (valread > 0) {
        buffer[valread] = '\0';
        printf("[CLIENT] Server request: %s\n", buffer);
        send(sock, "testuser", strlen("testuser"), 0);
    }
    
    valread = recv(sock, buffer, BUFFER_SIZE - 1, 0);
    if (valread > 0) {
        buffer[valread] = '\0';
        printf("[CLIENT] Server request: %s\n", buffer);
        send(sock, "client123", strlen("client123"), 0);
    }
    
    valread = recv(sock, buffer, BUFFER_SIZE - 1, 0);
    if (valread > 0) {
        buffer[valread] = '\0';
        if (strcmp(buffer, "AUTH_SUCCESS") == 0) {
            printf("[CLIENT] ✓ Authentication successful!\n\n");
        } else {
            printf("[CLIENT] ✗ Authentication failed!\n");
            close(sock);
            return NULL;
        }
    }
    
    /* Send test messages */
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║              CLIENT TO SERVER COMMUNICATION                ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n\n");
    
    const char *test_messages[] = {
        "Hello from Client",
        "Network Communication Test",
        "Packet Delivery Success",
        "Broadcasting Ready"
    };
    
    int msg_count = sizeof(test_messages) / sizeof(test_messages[0]);
    
    for (int i = 0; i < msg_count; i++) {
        printf("[CLIENT] Sending: %s\n", test_messages[i]);
        send(sock, test_messages[i], strlen(test_messages[i]), 0);
        
        sleep(1);
        
        valread = recv(sock, buffer, BUFFER_SIZE - 1, 0);
        if (valread > 0) {
            buffer[valread] = '\0';
            printf("[CLIENT] Received: %s\n\n", buffer);
        }
    }
    
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    close(sock);
    printf("[CLIENT] Disconnected from server\n");
    return NULL;
}

/* =====================================================================
 * MAIN FUNCTION - MODULE 9: CONTROL & SIMULATION
 * ===================================================================== */
void main_menu() {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║        COLLEGE COMPUTER NETWORK SIMULATION MENU            ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║  1. Display Network Configuration\n");
    printf("║  2. Start Server\n");
    printf("║  3. Start Client\n");
    printf("║  4. Simulate Broadcasting\n");
    printf("║  5. Simulate Packet Transmission\n");
    printf("║  6. Test Checksum Verification\n");
    printf("║  7. Help & Information\n");
    printf("║  8. Exit\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("Enter your choice: ");
}

void display_help() {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║           NETWORK SIMULATION - HELP & INFORMATION          ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║\n");
    printf("║ MODULE DESCRIPTIONS:\n");
    printf("║\n");
    printf("║ 1. LOGIN MODULE\n");
    printf("║    - Username: admin\n");
    printf("║    - Password: password\n");
    printf("║    - Attempts: 3 maximum\n");
    printf("║\n");
    printf("║ 2. TCP SERVER\n");
    printf("║    - Listens on 127.0.0.1:8080\n");
    printf("║    - Accepts multiple clients using pthreads\n");
    printf("║    - Authenticates each client\n");
    printf("║    - Echo server functionality\n");
    printf("║\n");
    printf("║ 3. TCP CLIENT\n");
    printf("║    - Connects to server\n");
    printf("║    - Sends test messages\n");
    printf("║    - Receives echo responses\n");
    printf("║\n");
    printf("║ 4. BROADCASTING\n");
    printf("║    - Simulates message distribution\n");
    printf("║    - Multiple recipient support\n");
    printf("║\n");
    printf("║ 5. PACKET SIMULATION\n");
    printf("║    - Displays packet structure\n");
    printf("║    - Shows IP conversion (inet_addr/inet_ntoa)\n");
    printf("║    - Checksum calculation\n");
    printf("║\n");
    printf("║ 6. ERROR DETECTION\n");
    printf("║    - Calculates message checksum\n");
    printf("║    - Verifies data integrity\n");
    printf("║\n");
    printf("║ 7. CONCURRENCY\n");
    printf("║    - pthreads for multi-client support\n");
    printf("║    - Thread-safe operations with mutex\n");
    printf("║    - Concurrent client handling\n");
    printf("║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
}

int main() {
    pthread_t server_tid, client_tid;
    int choice;
    char input_buffer[50];
    
    /* Seed for random numbers */
    srand(time(NULL));
    
    /* Login Authentication */
    if (!authenticate_user()) {
        exit(EXIT_FAILURE);
    }
    
    /* Main menu loop */
    while (1) {
        main_menu();
        fgets(input_buffer, sizeof(input_buffer), stdin);
        choice = atoi(input_buffer);
        
        switch (choice) {
            case 1:
                /* Display Network Configuration */
                display_network_configuration();
                break;
                
            case 2:
                /* Start Server */
                printf("\n[CONTROL] Starting server...\n");
                if (pthread_create(&server_tid, NULL, server_thread_func, NULL) != 0) {
                    perror("[CONTROL] Failed to create server thread");
                } else {
                    pthread_detach(server_tid);
                    sleep(2);
                }
                break;
                
            case 3:
                /* Start Client */
                printf("\n[CONTROL] Starting client...\n");
                sleep(1);
                if (pthread_create(&client_tid, NULL, client_thread_func, NULL) != 0) {
                    perror("[CONTROL] Failed to create client thread");
                } else {
                    pthread_join(client_tid, NULL);
                }
                break;
                
            case 4:
                /* Simulate Broadcasting */
                pthread_mutex_lock(&lock);
                if (client_count > 0) {
                    broadcast_message_to_clients("Broadcast: System Notification", 1);
                } else {
                    printf("\n[INFO] No clients connected for broadcasting\n");
                }
                pthread_mutex_unlock(&lock);
                break;
                
            case 5:
                /* Simulate Packet */
                printf("\nEnter message to simulate: ");
                char msg[BUFFER_SIZE];
                fgets(msg, sizeof(msg), stdin);
                msg[strcspn(msg, "\n")] = 0;
                simulate_packet(SERVER_IP, "192.168.1.100", PORT, 9000, msg, rand() % 10000);
                break;
                
            case 6:
                /* Test Checksum */
                printf("\nEnter message for checksum calculation: ");
                char chk_msg[BUFFER_SIZE];
                fgets(chk_msg, sizeof(chk_msg), stdin);
                chk_msg[strcspn(chk_msg, "\n")] = 0;
                
                unsigned short chk = calculate_checksum(chk_msg, strlen(chk_msg));
                printf("\n╔════════════════════════════════════════════════════════════╗\n");
                printf("║            ERROR DETECTION - CHECKSUM MODULE              ║\n");
                printf("╠════════════════════════════════════════════════════════════╣\n");
                printf("║ Message:  %s\n", chk_msg);
                printf("║ Checksum: 0x%04X (%u)\n", chk, chk);
                printf("╚════════════════════════════════════════════════════════════╝\n\n");
                verify_checksum(chk_msg, strlen(chk_msg), chk);
                printf("\n");
                break;
                
            case 7:
                /* Help */
                display_help();
                break;
                
            case 8:
                /* Exit */
                printf("\n╔════════════════════════════════════════════════════════════╗\n");
                printf("║                   PROGRAM TERMINATED                       ║\n");
                printf("║              Thank you for using our Network Simulator     ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n\n");
                server_running = 0;
                if (server_socket > 0) {
                    close(server_socket);
                }
                exit(EXIT_SUCCESS);
                
            default:
                printf("\n✗ Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}
