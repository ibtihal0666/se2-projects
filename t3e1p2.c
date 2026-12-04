#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <mqueue.h>

int main() {

    mqd_t mq;

    mq = mq_open("/my_mailbox", O_WRONLY);

    if (mq == -1) {
        perror("mq_open");
        return 1;
    }

    char message[256];

    while (1) {

        printf("Enter message: ");
        fgets(message, 256, stdin);

        message[strcspn(message, "\n")] = '\0';

        if (mq_send(mq, message, strlen(message) + 1, 0) == -1) {
            perror("mq_send");
            break;
        }

        printf("Message sent successfully!\n");

        if (strcmp(message, "exit") == 0) {
            break;
        }
    }

    mq_close(mq);

    return 0;
}