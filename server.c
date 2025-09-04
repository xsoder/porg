#include <stdio.h>
#include <unistd.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

#include <errno.h>

//https://github.com/qy9git/server-client/

#define PORT 3000 //unsigned
#define SIZE 500
int main(void)
{

    FILE *fp = fopen("index.cpc", "r");

    if(!fp) {
        perror("Can not open file");
        return 1;
    }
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

    if(!bind(fd, (struct sockaddr*)&addr, sizeof(addr))) {
        perror("Error while binding");
    }

    if(listen(fd, 1))  { // man 2 listen
       perror("Unable to listen");
   }

   printf("[LOG]: Started server at %u", PORT);


   for(;;) {
       int cfd = accept(fd, NULL, NULL);
       
       if (cfd<0) {
           perror("Failed to accept le client connection");
       }

       char buf[SIZE];
       while(1) {
           ssize_t ret = fread(buf, SIZE, 1, fp);
           if(ret < 0) {
               perror("Could not read file");
               break;
           }
           write(fd, buf, sizeof(buf));
           if(ret != sizeof(buf))
               break;
       }

       close(cfd);
   }
}
