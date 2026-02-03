#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include <signal.h>

int server_fd = -1;
int new_socket = -1;

void termination_handler(int signum) {
    printf("\nCaught signal (%d). Terminating...\n", signum);

    // printf("new_socket: %d\n", new_socket);

    if (server_fd >= 0) {
        close(server_fd);
        printf("closed server_fd\n");
    }

    if (new_socket >= 0) {
        close(new_socket);
        printf("closed new_socket\n");
    }

    _exit(0); // async-signal-safe ??? what the fuck does that mean
}

int main() {
    struct sigaction sa;
    sa.sa_handler = termination_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("Error registering signal handler for SIGINT");
        exit(EXIT_FAILURE);
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));

    int PORT = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 0) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while(1) {
        // int new_socket;
        int addrlen = sizeof(serv_addr);

        if ((new_socket = accept(server_fd, (struct sockaddr*)&serv_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            continue;
        }

        printf("connected accepted from the client\n");

        char *hello = "Connected to server";
        send(new_socket, hello, strlen(hello), 0);

        while (1) {
            char recv_buffer[1024];
            int bytes_read = recv(new_socket, recv_buffer, 1024, 0);

            if (bytes_read == 0) {
                break;
            }

            printf("%s\n", recv_buffer);
        }

        close(new_socket);
        printf("client disconnected, waiting for next client\n");
    }

    close(server_fd);
    return 0;
}