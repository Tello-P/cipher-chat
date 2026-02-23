#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include "protocol.h"

void* receive_handler(void* socket_desc) {
    int sock = *(int*)socket_desc;
    ChatPacket packet;

    while (1) {
        memset(&packet, 0, sizeof(ChatPacket));
        ssize_t valread = recv(sock, &packet, sizeof(ChatPacket), 0);

        if (valread > 0) {
            printf("\n[%s]: %s\n", packet.sender_user, packet.payload);
            printf("> "); // Re-print prompt
            fflush(stdout);
        } else if (valread == 0) {
            printf("\n[SYSTEM] Server disconnected.\n");
            exit(0);
        }
    }
    return NULL;
}

int connect_to_router(const char* ip, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port)
    };
    inet_pton(AF_INET, ip, &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection Failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

void send_chat_packet(int sock, uint32_t type, const char* to, const char* from, const char* msg) {
    ChatPacket packet;
    memset(&packet, 0, sizeof(ChatPacket));
    packet.type = type;
    if (to)   strncpy(packet.target_user, to, MAX_NAME - 1);
    if (from) strncpy(packet.sender_user, from, MAX_NAME - 1);
    if (msg)  strncpy(packet.payload, msg, MAX_MSG - 1);

    send(sock, &packet, sizeof(ChatPacket), 0);
}

int main(int argc, char const* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <your_name>\n", argv[0]);
        return 1;
    }

    int sock = connect_to_router("127.0.0.1", 8080);
    const char* my_name = argv[1];

    send_chat_packet(sock, LOGIN, NULL, my_name, NULL);

    pthread_t recv_tid;
    if (pthread_create(&recv_tid, NULL, receive_handler, (void*)&sock) < 0) {
        perror("Could not create thread");
        return 1;
    }

    printf("Logged in as %s. Type: <target> <message>\n", my_name);

    char target[MAX_NAME];
    char message[MAX_MSG];

    while (1) {
        printf("> ");
        if (scanf("%31s %[^\n]", target, message) == 2) {
            send_chat_packet(sock, PRIVATE_MSG, target, my_name, message);
        }
    }

    close(sock);
    return 0;
}
