//COEN 146L : Lab3, step 1: TCP server that accepts a client connection for file transfer
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
//Declare socket file descriptor.
int sockfd;
int connfd;
//Declare receiving and sending buffers of size 10 bytes
char send_buf[10];
char recv_buf[10];
char fname[100];
//Declare server address to which to bind for receiving messages and client address to fill in sending address
struct sockaddr_in servAddr, clienAddr;
socklen_t addrLen;
//Connection handler for servicing client request for file transfer
void* connectionHandler(void* sock){
    int sock_fd = *(int*)sock;
    int n;
    FILE *fp;
    //get the connection descriptor
    //Connection established, server begins to read and write to the connecting client
    printf("Connection Established with client IP: %s and Port: %d\n",
    inet_ntoa(clienAddr.sin_addr), ntohs(clienAddr.sin_port));
    //receive name of the file from the client
    if (read(sock_fd, fname, sizeof(fname)) <  0) //reads data coming from the network
    {
        perror("Error reading from the socket");
        return NULL;
    }
    //open file and send to client
    fp = fopen(fname, "rb"); //opens the file in "read binary" mode
    if (fp == NULL)
    {
        perror("file not found");
        return NULL;
    }
    //read file and send to connection descriptor
    while ((n = fread(send_buf, 1, sizeof(send_buf), fp)) > 0) // reads a chunk of bytes from the file to the buffer and returns # of bytes read
    {
        if (write(sock_fd, send_buf, n) < 0) //takes the bytes from buffer and sends them out the socket to the client
        {
            perror("Error writing to the socket");
            break;
        }
    }
    printf("File transfer complete\n");
    //close file
    fclose(fp);
    //Close connection descriptor
    close(sock_fd);
    return 0;
}
int main(int argc, char *argv[]){
    //Get from the command line, server IP, src and dst files.
    if (argc != 2){  //ensures you provide a port number
        printf ("Usage: %s <port #> \n",argv[0]);
        exit(0); // exit if not
    }
    //Open a TCP socket, if successful, returns a descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) //creates the socket end point with IPv4 address and TCP
    {
        perror("socket creation failed");
        exit(1); //exit if failure
    }
    //Setup the server address to bind using socket addressing structure
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = htonl(INADDR_ANY); //bind to any local interfaces for potential connection
    servAddr.sin_port = htons(atoi(argv[1])); //covert port to network byte order
    //bind IP address and port for server endpoint socket
    if (bind(sockfd, (struct sockaddr *)&servAddr, sizeof(servAddr)) < 0) //bind the server address and the socket we created together
    {
        perror("bind failed");
        close(sockfd);
        exit(1);
    }
    // Server listening to the socket endpoint, and can queue 5 client requests
    listen(sockfd, 5); //socket waits for calls. first 5 wait in line. 6th would be rejected
    printf("Server listening/waiting for client at port 5000\n");
    //Server accepts the connection and call the connection handler
    addrLen = sizeof(clienAddr);
    connfd = accept(sockfd, (struct sockaddr *)&clienAddr, &addrLen); //sits here until someone tries to connect. takes the value of the new socket descriptor when it connects
    if (connfd < 0)
    {
        perror("accept failed");
        close(sockfd);
        exit(1);
    }
    int *new_sock = malloc(1);
    *new_sock = connfd;
    connectionHandler(new_sock); //passes off to our connection handler
    //close socket descriptor
    close(sockfd);
    return 0;
}
