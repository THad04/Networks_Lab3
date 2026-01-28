//COEN 146L : Lab3, step 3: concurrent TCP server that accepts and responds to multiple client connection requests, each requesting a file transfer
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
//Define the number of clients/threads that can be served
#define N 100
int threadCount = 0;
pthread_t clients[N]; //declaring N threads
//Declare socket and connection file descriptors.
int sockfd;
//Declare receiving and sending buffers of size 10 bytes
//Declare server address to which to bind for receiving messages and client address to fill in sending address
struct sockaddr_in servAddr, clienAddr;
socklen_t addrLen = sizeof(clienAddr);
//Connection handler (thread function) for servicing client requests for file transfer
void* connectionHandler(void* sock){
//declare buffer holding the name of the file from client
    int connfd = *((int*)sock);
    free(sock);
    int n;
    FILE *fp;
    char local_fname[100];
    char local_buf[10];
//Connection established, server begins to read and write to the connecting client
    printf("Connection Established with client IP: %s and Port: %d\n",
    inet_ntoa(clienAddr.sin_addr), ntohs(clienAddr.sin_port));
    sleep(5); //delay used for demo
//receive name of the file from the client
    if (read(connfd, local_fname, sizeof(local_fname)) < 0)
    {
        perror("Error reading from the socket");
        close(connfd);
        pthread_exit(0);
    }
//open file and send to client
    fp = fopen(local_fname, "rb");
    if (fp == NULL)
    {
        perror("file not found");
        close(connfd);
        pthread_exit(NULL);
    }
//read file and send to connection descriptor
    while ((n = fread(local_buf, 1, sizeof(local_buf), fp)) > 0)
    {
        write(connfd, local_buf, n);
    }
printf("File transfer complete\n");
//close file
    fclose(fp);
//Close connection descriptor
    close(connfd);
    pthread_exit(0);
}
int main(int argc, char *argv[]){
//Get from the command line, server IP, src and dst files.
    if (argc != 2){
    printf ("Usage: %s <port #> \n",argv[0]);
    exit(0);
}
//Open a TCP socket, if successful, returns a descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 )
    {
        perror("socket creation failed");
        exit(1);
    }
//Setup the server address to bind using socket addressing structure
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servAddr.sin_port = htons(atoi(argv[1]));
//bind IP address and port for server endpoint socket
    if (bind(sockfd, (struct sockaddr *)&servAddr, sizeof(servAddr)) < 0)
    {
        perror("bind failed");
        close(sockfd);
        exit(1);
    }
// Server listening to the socket endpoint, and can queue 5 client requests
    listen(sockfd, 5);
    printf("Server listening/waiting for client at port 5000\n");
    while (1){
//Server accepts the connection and call the connection handler
        int *new_sock = malloc(sizeof(int));
        *new_sock = accept(sockfd, (struct sockaddr *)&clienAddr, &addrLen);
        if (*new_sock < 0)
        {
            perror("accept failed");
            free(new_sock);
            continue;
        }
        if(pthread_create(&clients[threadCount], NULL, connectionHandler, (void*)new_sock) < 0){
            perror("Unable to create a thread");
            free(new_sock);
            exit(0);
        }
        else
        {
            printf("Thread %d has been created to service client request\n",++threadCount);
        }
    }
    for(int i = 0; i < threadCount; i++){
        pthread_join(clients[i], NULL);
    }
    return 0;
}

