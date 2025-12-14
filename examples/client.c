#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE];
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Ошибка создания сокета");
        exit(EXIT_FAILURE);
    }
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Ошибка подключения");
        close(sock);
        exit(EXIT_FAILURE);
    }
    
    printf("Подключено к серверу\n");
    
    strcpy(message, "Hello from C client!");
    send(sock, message, strlen(message), 0);
    printf("Отправлено: %s\n", message);
    
    memset(buffer, 0, BUFFER_SIZE);
    int recv_len = recv(sock, buffer, BUFFER_SIZE - 1, 0);
    if (recv_len > 0) {
        buffer[recv_len] = '\0';
        printf("Получено от сервера: %s\n", buffer);
    }
    
    close(sock);
    printf("Соединение закрыто\n");
    
    return 0;
}
