#include <stdio.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

#include <errno.h>

#define PORT 3000 // unsigned

int main(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0); //man tcp

    if(fd < 0) {
        perror("Error creating a socket");
        return 1;
    }
    
    struct sockaddr_in addr = {
        .sin_family=AF_INET,
        .sin_port=htons(PORT),
        .sin_addr=INADDR_LOOPBACK
    };

    int ov = 1;
    setsockopt(fd, SOL_SOCKET, SO_PEEK_OFF, &ov, sizeof(ov));
    if(connect(fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) { //man 2 connect
        perror("Error while connecting socket");
        return 1;
    }

}
