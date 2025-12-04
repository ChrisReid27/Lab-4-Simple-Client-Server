#include <netinet/in.h> //structure for storing address information 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h> 
#include <sys/socket.h> //for socket APIs 
#include <sys/types.h> 
#include <unistd.h>
#include <signal.h>
#include "list.h"

#define PORT 9001
#define ACK "ACK"
#define MAX_BUFFER_SIZE 1024

// GLOBAL VARIABLES (Accessible by the signal handler)
list_t *mylist = NULL;
int servSockD = -1; 
int clientSocket = -1;

// GRACEFUL SHUTDOWN
void graceful_shutdown() {
    // 1. Deallocate the linked list
    if (mylist != NULL) {
        list_free(mylist);
        printf("Linked list deallocated.\n");
    }

    // 2. Close the socket file descriptors
    if (clientSocket != -1) {
        close(clientSocket);
        printf("Client socket closed.\n");
    }
    if (servSockD != -1) {
        close(servSockD);
        printf("Server socket closed.\n");
    }
    
    // 3. Terminate the process
    exit(0);
}

// SIGNAL HANDLER FUNCTION for graceful shutdown (Ctrl+C)
void handle_sigint(int sig) {
    printf("\n\n*** SIGINT received. Shutting down server gracefully... ***\n");
    graceful_shutdown();
}


int main (int argc, char const* argv[]) {

     int n, val, idx; 

 // string store data to recv/send to/from client 
 char buf[MAX_BUFFER_SIZE];
 char sbuf[MAX_BUFFER_SIZE];
 char* token;

  // define server address 
  struct sockaddr_in servAddr; 

  // Register Signal Handler
  signal(SIGINT, handle_sigint);
  printf("Server running on port %d. Press Ctrl+C to shut down gracefully.\n", PORT);

  // create server socket and assign to global variable
  servSockD = socket(AF_INET, SOCK_STREAM, 0);
    if (servSockD < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    // Set socket option to allow address reuse immediately after close
    int opt = 1;
    setsockopt(servSockD, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));


  servAddr.sin_family = AF_INET; 
  servAddr.sin_port = htons(PORT); 
  servAddr.sin_addr.s_addr = INADDR_ANY; 

  // bind socket to the specified IP and port 
  if (bind(servSockD, (struct sockaddr*)&servAddr, sizeof(servAddr)) < 0) {
        perror("Bind failed");
        close(servSockD);
        exit(1);
    }

     // listen for connections 
     listen(servSockD, 1); 
     printf("Waiting for client connection...\n");

     // integer to hold client socket, assigned to global variable
     clientSocket = accept(servSockD, NULL, NULL); 
     if (clientSocket < 0) {
        perror("Accept failed");
        close(servSockD);
        exit(1);
    }
    printf("Client connected! Ready to process commands.\n");

 mylist = list_alloc();
 // create the list, assigned to global variable

    while(1){
        memset(sbuf, '\0', MAX_BUFFER_SIZE);
        
        // recvs messages from client socket 
        n = recv(clientSocket, buf, sizeof(buf) - 1, 0); // leave space for null terminator
        buf[n] = '\0';

        if (n <= 0) {
             printf("Client disconnected or error occurred.\n");
             graceful_shutdown();
        }
        
        token = strtok(buf, " \n");
        
        if (token == NULL) {
            continue;
        }
    
						if(strcmp(token,"exit") == 0){
							  graceful_shutdown();
						}
						else if(strcmp(token,"get_length") == 0){
								// Make a Call
								val = list_length(mylist);
								sprintf(sbuf,"%s%d", "Length = ", val);
						}
						else if(strcmp(token,"add_front") == 0){
							  token = strtok(NULL, " \n");  // get next token (value)
                if (token != NULL) {
                val = atoi(token);
                list_add_to_front(mylist, val);
                sprintf(sbuf,"%s %d", ACK, val);
                } else {
                sprintf(sbuf, "ERROR: Missing value for add_front");
                }
						}
						else if(strcmp(token,"remove_position") == 0){
							  token = strtok(NULL, " \n");
                if (token != NULL) {
                    idx = atoi(token);
                    val = list_remove_at_index(mylist, idx);
                    if (val != -1) {
                        sprintf(sbuf,"REMOVED %d from index %d", val, idx);
                    } else {
                        sprintf(sbuf,"ERROR: Invalid index or list is empty");
                    }
                } else {
                    sprintf(sbuf, "ERROR: Missing index for remove_position");
                }
						}
						else if(strcmp(token,"print") == 0){
            char *listStr = listToString(mylist);
            // Ensures memory is freed and handle broken listToString (if it returns NULL)
            if (listStr) {
                sprintf(sbuf, "LIST: %s", listStr);
                free(listStr); 
            } else {
                sprintf(sbuf, "ERROR: Could not retrieve list content.");
            }
        }

						// Add to back
            else if(strcmp(token,"add_back") == 0){
                token = strtok(NULL, " \n"); // get value
                if (token != NULL) {
                    val = atoi(token);
                    list_add_to_back(mylist,val);
                    sprintf(sbuf,"%s %d", ACK, val);
                } else {
                    sprintf(sbuf, "ERROR: Missing value for add_back");
                }
            }
            // Insert at position
            else if(strcmp(token,"add_position") == 0){
                token = strtok(NULL, " \n");  // get value
                if (token != NULL) {
                    val = atoi(token);
                    token = strtok(NULL, " \n");  // get index
                    if (token != NULL) {
                        idx = atoi(token);
                        list_add_at_index(mylist, val, idx);
                        sprintf(sbuf,"%s %d at index %d", ACK, val, idx);
                    } else {
                        sprintf(sbuf, "ERROR: Missing index for add_position");
                    }
                } else {
                    sprintf(sbuf, "ERROR: Missing value/index for add_position");
                }
            }
            // Remove from front
            else if(strcmp(token,"remove_front") == 0){
                val = list_remove_from_front(mylist);
                if (val != -1) {
										sprintf(sbuf,"%s%d", "REMOVED ", val);
                } else {
                    sprintf(sbuf,"%s", "ERROR: List is empty");
                }
            }
            // Remove from back
            else if(strcmp(token,"remove_back") == 0){
                val = list_remove_from_back(mylist);
                if (val != -1) {
                    sprintf(sbuf,"%s%d", "REMOVED ", val);
                } else {
                    sprintf(sbuf,"%s", "ERROR: List is empty");
                }
            }
            // Check membership
            else if(strcmp(token,"is_in") == 0){
                token = strtok(NULL, " ");  // get value
                val = atoi(token);
                bool found = list_is_in(mylist,val);
                sprintf(sbuf,"%s%d: %s", "Value ", val, found ? "TRUE" : "FALSE");
            }
            // Return element at index
            else if(strcmp(token,"get") == 0){
                token = strtok(NULL, " \n");  // get index
                if (token != NULL) {
                    idx = atoi(token);
                    val = list_get_elem_at(mylist,idx);
                    if (val != -1) { 
                        sprintf(sbuf,"ELEM at index %d is %d", idx, val);
                    } else {
                        sprintf(sbuf,"ERROR: Index %d out of bounds", idx);
                    }
                } else {
                    sprintf(sbuf, "ERROR: Missing index for get");
                }
            }
            // Return index of element
            else if(strcmp(token,"get_index_of") == 0){
                token = strtok(NULL, " \n");  // get value
                if (token != NULL) { // FIX: Input sanitation check
                    val = atoi(token);
                    idx = list_get_index_of(mylist,val);
                    if (idx != -1) {
                        sprintf(sbuf,"INDEX of %d is %d", val, idx);
                    } else {
                        sprintf(sbuf,"NOT FOUND: Value %d is not in list", val);
                    }
                } else {
                    sprintf(sbuf, "ERROR: Missing value for get_index_of");
                }
            }
            else {
								sprintf(sbuf, "%s", "ERROR: Unknown command");
            }


            // Send only the bytes actually written to sbuf (strlen(sbuf))
            send(clientSocket, sbuf, strlen(sbuf), 0);
    }
  
    return 0; 
}