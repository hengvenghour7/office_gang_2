#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <networkHelpers.h>

#include <fcntl.h>
#include <stdlib.h>

#include "SGame.h"
#include "STime.h"

#include <pthread.h>

int status;
struct addrinfo hints;
struct addrinfo *servinfo;
struct sockaddr_storage their_addr;
socklen_t addr_size;
double timeInterval = 1/60;

void* foo(void* arg)
{
    while (true)
    {
        /* code */
        printf("Thread is running\n");
    }
    
    return NULL;
}
void* func2(void* arg)
{
    while (true)
    {
        printf("thread 2 %s\n", (char*)arg);
    }
    
}

int main (void) {

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_DGRAM;
    char buf[100];
    int onlineID = 1;
    double lastServerTime = getServerTime();

    // pthread_t thread_1;
    // pthread_t thread_2;

    // pthread_create(&thread_1, NULL, foo, NULL);
    // pthread_create(&thread_2, NULL, func2, "my man is dumb");
    // pthread_join(thread_1, NULL);

    SGame game = createGame();

    status = getaddrinfo("localhost", "4950", &hints, &servinfo);
    if (status != 0) {
        fprintf(stderr,"getaddrinfo: %s\n", gai_strerror(status));
    }
    int sockfd = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol);
    
    bind(sockfd, servinfo->ai_addr, servinfo->ai_addrlen);
    int flags = fcntl(sockfd, F_GETFL, 0);
    fcntl(sockfd, F_SETFL, flags | O_NONBLOCK);

    bool isWaitingRes = true;
    double lastSendTime = getServerTime();
    double arriveTime = getServerTime();
    double latency = 0, check_time = 0;
    
    while (1)
    {
        /* code */
        // int new_fd = accept(sockfd, (struct sockaddr *)&their_addr, &addr_size);
        double currentServerTime = getServerTime();
        double deltaTime = currentServerTime - lastServerTime;
        lastServerTime = currentServerTime;
        timeInterval += deltaTime;

        
         
        addr_size = sizeof their_addr;
            int yes = 1;
            int bytes_sent;
            

            ssize_t received = recvfrom(sockfd, buf, 100 -1, 0,
                (struct sockaddr *)&their_addr,
                &addr_size
            );
            if (received > 0 && isWaitingRes)
            {
                arriveTime = getServerTime();

                // printf("Last send: %.9f\n", lastSendTime);
                // printf("Arrival:   %.9f\n", arriveTime);
                // printf("Difference: %.9f\n", arriveTime - lastSendTime);

                latency = (arriveTime - lastSendTime) * 0.5;
                check_time = arriveTime - latency;
                // printf("Latency: %.6f ms\n", latency * 1000.0);

                isWaitingRes = false;
            }
            if (strcmp(buf, "initial_connection") == 0) {
                printf("new connection established\n");
                addSPlayer(&game, onlineID);
                
                char* tempData = getGameDataAsString(&game);
                char* gameData = malloc(2080);
                gameData[0] = '\0';
                addIntToString(gameData, onlineID);
                strcat(gameData, ",");
                strcat(gameData, tempData);
                printf("%s \n", gameData);
                buf[0] = ' ';
                // printf("ggg %s\n", gameData);
                bytes_sent = sendto(sockfd, gameData, 100, 0, 
                (struct sockaddr *)&their_addr,
                addr_size
                );
                free(tempData);
                free(gameData);
                onlineID++;
            }
            else
            {
                
                if (timeInterval > 0.2)
                {
                    char* str = malloc(100);
                    strcpy(str, buf);
                    printf("recieved dddd %s \n", buf);
                    char* myPtr = strtok(str, ",");
                    
                    while (myPtr != NULL)
                    {
                            // printf("tt %f\n", timeInterval);
                            timeInterval = 0.0;
                            int temp_id, x, y, state;

                            temp_id = atoi(myPtr);
                            myPtr = strtok(NULL, ",");
                            if (myPtr == NULL) break;
                            x = atoi(myPtr);
                            myPtr = strtok(NULL, ",");
                            if (myPtr == NULL) break;
                            y = atoi(myPtr);
                            myPtr = strtok(NULL, ",");
                            state = atoi(myPtr);
                            myPtr = strtok(NULL, ",");
                            updateSPlayers(&game, temp_id, x, y, state, currentServerTime, latency);
                        }
                        // free(str);
                }
                // printf("received playerrr %s \n", buf);
                char* gameData2 = getGameDataAsString(&game);
                bytes_sent = sendto(sockfd, gameData2, 100, 0, 
                    (struct sockaddr *)&their_addr,
                    addr_size
                );
                if (!isWaitingRes)
                {
                    isWaitingRes = true;
                }
                lastSendTime = getServerTime();
                // printf("dd %s \n", gameData2);
                free(gameData2);
            }
    }
    
    return 0;
}