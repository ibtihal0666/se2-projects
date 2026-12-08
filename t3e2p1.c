#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

int main() {

    int server_fd, client_fd;
    struct sockaddr_in address;// struct for address fih les informations
    char buffer[1024];// fih l msgs

    server_fd = socket(AF_INET, SOCK_STREAM, 0);// create socket //ipv4, tcp

    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;// server can accept connections from any IP address
    address.sin_port = htons((5000));// n7wlo num t3 l jihaz ll network num

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));// nrbt socket b server w l address

    listen(server_fd, 5);// listen for incoming connections, max 5 pending connections

    printf("Server waiting for client...\n");

    client_fd = accept(server_fd, NULL, NULL);// n9bl l connection from client

    while (1) {

        int n = recv(client_fd, buffer, 1023, 0);// nst9bl l msgs from client n num bytes received

        if (n <= 0)// means close connection or error
            break;

        buffer[n] = '\0';

        if (strcmp(buffer, "HELLO") == 0) {
            send(client_fd, "Hello Client!", 13, 0);
        }

        else if (strcmp(buffer, "TIME") == 0) {
            time_t t = time(NULL);
            char *current_time = ctime(&t);// t7wlo l string
            send(client_fd, current_time, strlen(current_time), 0);// strln t7sb tol al nass
        }

        else if (strcmp(buffer, "QUIT") == 0) {
            send(client_fd, "Goodbye!", 8, 0);
            break;
        }
    }

    close(client_fd);
    close(server_fd);

    return 0;
}