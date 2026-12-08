#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>
#include <ctype.h>

int main() {

    int server_fd, client_fd;
    struct sockaddr_in address;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(5000);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));

    listen(server_fd, 5);

    printf("Server waiting for client...\n");

    while (1) {

        client_fd = accept(server_fd, NULL, NULL);

        if (client_fd == -1)
            continue;

        printf("Client connected!\n");

        while (1) {

            int n = recv(client_fd, buffer, 1023, 0);

            if (n <= 0)
                break;

            buffer[n] = '\0';

            if (strcmp(buffer, "HELLO") == 0) {

                send(client_fd, "Hello Client!", 13, 0);

            }

            else if (strcmp(buffer, "TIME") == 0) {

                time_t t = time(NULL);
                char *current_time = ctime(&t);

                send(client_fd, current_time, strlen(current_time), 0);

            }

            else if (strncmp(buffer, "UPPER ", 6) == 0) {

                for (int i = 6; buffer[i] != '\0'; i++) {
                    buffer[i] = toupper((unsigned char)buffer[i]);
                }

                send(client_fd, buffer + 6, strlen(buffer + 6), 0);

            }

            else if (strncmp(buffer, "LENGTH ", 7) == 0) {

                char result[50];

                int len = strlen(buffer + 7);

                sprintf(result, "%d", len);

                send(client_fd, result, strlen(result), 0);

            }

            else if (strcmp(buffer, "QUIT") == 0) {

                send(client_fd, "Goodbye!", 8, 0);

                break;

            }

            else {

                send(client_fd, "Unknown command!", 16, 0);

            }
        }

        close(client_fd);

        printf("Client disconnected.\n");
    }

    close(server_fd);

    return 0;
}