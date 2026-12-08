#include <stdio.h>// printf, fgets, perror
#include <stdlib.h>
#include <string.h>// strlen, strcmp, strcspn
#include <unistd.h>// close()
#include <sys/socket.h>// socket(), connect(), send(), recv()
#include <arpa/inet.h>// inet_addr()

int main() {

    int sock;
    struct sockaddr_in server;
    char buffer[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);// ipv4, tcp

    if (sock == -1) {
        perror("socket");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");// n7wlo l ip address ll network num

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {// client's socket, address of the server, size of the address
        perror("connect");
        close(sock);
        return 1;
    }

    printf("Connected to Server!\n");

    while (1) {

        printf("Enter command: ");
        fgets(buffer, sizeof(buffer), stdin);

        buffer[strcspn(buffer, "\n")] = '\0';// ki ndir enter nbdl \n l \0

        send(sock, buffer, strlen(buffer), 0);

        int n = recv(sock, buffer, 1023, 0);

        if (n <= 0)
            break;

        buffer[n] = '\0';

        printf("Server: %s\n", buffer);

        if (strcmp(buffer, "Goodbye!") == 0)
            break;
    }

    close(sock);

    return 0;
}