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

// --- GLOBAL VARIABLES (Accessible by the signal handler) ---
list_t *mylist = NULL;
int servSockD = -1; 
int clientSocket = -1;
// -----------------------------------------------------------

// --- SIGNAL HANDLER FUNCTION for graceful shutdown (Ctrl+C) ---
void handle_sigint(int sig) {
    printf("\n\n*** SIGINT received. Shutting down server gracefully... ***\n");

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
// -------------------------------------------------------------

int main (int argc, char const* argv[]) {

     int n, val, idx; 

 // string store data to recv/send to/from client 
 char buf[1024];
 char sbuf[1024];
 char* token;

 // define server address 
  struct sockaddr_in servAddr; 

  // --- Register Signal Handler ---
  signal(SIGINT, handle_sigint);
  printf("Server running on port %d. Press Ctrl+C to shut down gracefully.\n", PORT);
    // ---------------------------------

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

/*int main(int argc, char const* argv[]) 
{ 
  
	  int n, val, idx;
    // create server socket similar to what was done in 
    // client program 
    int servSockD = socket(AF_INET, SOCK_STREAM, 0); 
  
    // string store data to recv/send to/from client 
    char buf[1024];
		char sbuf[1024];
    char* token;

    // define server address 
    struct sockaddr_in servAddr; 
  
	  // list
		list_t *mylist;


    servAddr.sin_family = AF_INET; 
    servAddr.sin_port = htons(PORT); 
    servAddr.sin_addr.s_addr = INADDR_ANY; 
  
    // bind socket to the specified IP and port 
    bind(servSockD, (struct sockaddr*)&servAddr, 
         sizeof(servAddr)); 
  
    // listen for connections 
    listen(servSockD, 1); 
  
    // integer to hold client socket. 
    int clientSocket = accept(servSockD, NULL, NULL); 

    mylist = list_alloc();  // create the list */

    while(1){
        // recvs messages from client socket 
        n = recv(clientSocket, buf, sizeof(buf), 0);
				buf[n] = '\0';

        if(n > 0){
            token = strtok(buf, " ");
    
						if(strcmp(token,"exit") == 0){
							  list_free(mylist);
							  exit(1);
						}
						else if(strcmp(token,"get_length") == 0){
								// Make a Call
								val = list_length(mylist);
								sprintf(sbuf,"%s%d", "Length = ", val);
						}
						else if(strcmp(token,"add_front") == 0){
							  token = strtok(NULL, " ");  // get next token (value)
								val = atoi(token);
								// Make a Call
								sprintf(sbuf,"%s%d", ACK, val);
								list_add_to_front(mylist,val);
						}
						else if(strcmp(token,"remove_position") == 0){
							  token = strtok(NULL, " ");
								idx = atoi(token);
								// Make a Call
								val = list_remove_at_index(mylist,idx);
								sprintf(sbuf,"%s%d", ACK, val);
						}
						else if(strcmp(token,"print") == 0){
							  sprintf(sbuf,"%s", listToString(mylist));
						}
						// ADD THE OTHER OPERATIONS
						// Add to back
            else if(strcmp(token,"add_back") == 0){
								token = strtok(NULL, " ");  // get value
              	val = atoi(token);
              	list_add_to_back(mylist,val);
                sprintf(sbuf,"%s%d", "ACK ", val);
            }
            // Insert at index
            else if(strcmp(token,"add_index") == 0){
            		token = strtok(NULL, " ");  // get value
                val = atoi(token);
                token = strtok(NULL, " ");  // get index
                idx = atoi(token);
                list_add_at_index(mylist,val,idx);
                sprintf(sbuf,"%s%d at %d", "ACK ", val, idx);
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
            else if(strcmp(token,"get_elem") == 0){
                token = strtok(NULL, " ");  // get index
                idx = atoi(token);
                val = list_get_elem_at(mylist,idx);
                if (val != -1) { // Assuming -1 for get_elem_at means failure
										sprintf(sbuf,"%s%d", "ELEM ", val);
                } else {
                    sprintf(sbuf,"%s", "ERROR: Index out of bounds");
                }
            }
            // Return index of element
            else if(strcmp(token,"get_index_of") == 0){
                token = strtok(NULL, " ");  // get value
                val = atoi(token);
                idx = list_get_index_of(mylist,val);
                if (idx != -1) {
                    sprintf(sbuf,"%s%d", "INDEX ", idx);
                } else {
                    sprintf(sbuf,"%s", "NOT FOUND");
                }
            }
            else {
								sprintf(sbuf, "%s", "ERROR: Unknown command");
            }


                // send's messages to client socket 
            send(clientSocket, sbuf, sizeof(sbuf), 0);
        }
				memset(buf, '\0', 1024);
    }
  
    return 0; 
}