#include <stdio.h>// print & perror
#include <string.h>//strcmp to compare strings
#include <fcntl.h>// O_CREATE & O_RDONLY
#include <sys/stat.h>
#include <mqueue.h>// message queue

int main() {

    mqd_t mq;// mail box like a key allow the pgm to use mail box 
    struct mq_attr attr;// mailbox's paramaters what is inside it
// hado homa
    attr.mq_flags = 0;
    attr.mq_maxmsg = 5;
    attr.mq_msgsize = 256;
    attr.mq_curmsgs = 0;

    mq = mq_open("/my_mailbox", O_CREAT | O_RDONLY, 0644, &attr);// open mailbox ismo /my_mailbox

    if (mq == -1) {
        perror("mq_open");
        return 1;
    }

    char message[257];
    int n;

    while (1) {

        n = mq_receive(mq, message, 256, NULL);

        if (n == -1) {
            perror("mq_receive");
            break;
        }

        message[n] = '\0';

        printf("Received: %s\n", message);

        if (strcmp(message, "exit") == 0) {
            break;
        }
    }

    mq_close(mq);
    mq_unlink("/my_mailbox");

    return 0;
}