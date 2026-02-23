#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include "protocol.h"

#define MAX_CLIENTS 10

typedef struct {
  int socket;
  char name[MAX_NAME];
} ClientNode;

ClientNode clients[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

void* client_handler(void* arg) {
  int client_soc = *(int*)arg;
  free(arg);
  ChatPacket packet;

  while (1) {
    memset(&packet, 0, sizeof(ChatPacket));
    int bytes = recv(client_soc, &packet, sizeof(ChatPacket), 0);

    if (bytes <= 0) break;

    if (packet.type == LOGIN) {
      pthread_mutex_lock(&clients_mutex);
      clients[client_count].socket = client_soc;
      strncpy(clients[client_count].name, packet.sender_user, MAX_NAME - 1);
      client_count++;
      pthread_mutex_unlock(&clients_mutex);
      printf("[SERVER] %s joined.\n", packet.sender_user);
    } 
    else if (packet.type == PRIVATE_MSG) {
      pthread_mutex_lock(&clients_mutex);
      for (int i = 0; i < client_count; i++) {
        if (strcmp(clients[i].name, packet.target_user) == 0) {
          send(clients[i].socket, &packet, sizeof(ChatPacket), 0);
        }
      }
      pthread_mutex_unlock(&clients_mutex);
    }
  }
  close(client_soc);
  return NULL;
}

int main() {
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in addr = { .sin_family = AF_INET, .sin_addr.s_addr = INADDR_ANY, .sin_port = htons(8080) };

  bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
  listen(server_fd, 5);
  printf("[SERVER] Running...\n");

  while(1) {
    int* new_sock = malloc(sizeof(int));
    *new_sock = accept(server_fd, NULL, NULL);
    pthread_t tid;
    pthread_create(&tid, NULL, client_handler, new_sock);
    pthread_detach(tid);
  }
  return 0;
}
