#include <signal.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>  
#include <sys/socket.h>
#include <sys/time.h>  
#include <unistd.h>    

#include "common.h"

int clients[1024];
int nclients = 0;


void check_signal(int signal_recu){ // fonction qui gere CTRL-C
  if (signal_recu == SIGINT){
  	for (unsigned int i = 0; i < nclients; i++){ //shutdown tous les socket connecté au server ce qui cause la fermeture des client socket.
  	  if ( shutdown(clients[i],SHUT_RDWR) == 0 ){}
  	}
  	
	printf("\33[2K\r");
  	printf("\nServer disconecté\n");
  	sleep(1);
  	exit(0); 	
  	
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("les arguments sont incorrect\n");
    printf("format : ./server <port>\n");
    exit(0);
  }

  int opt = 1;
  int master_socket = checked(socket(AF_INET, SOCK_STREAM, 0));
  checked(setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)));

  // creation d'un socket
  struct sockaddr_in address;
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(8080);
  checked(bind(master_socket, (struct sockaddr *)&address, sizeof(address)));
  checked(listen(master_socket, 3));

  size_t addrlen = sizeof(address);
  fd_set readfds;
  
  signal(SIGINT, check_signal);
  
  while (true) {
    FD_ZERO(&readfds);
    FD_SET(master_socket, &readfds);
    int max_fd = master_socket;
    for (int i = 0; i < nclients; i++) {
      FD_SET(clients[i], &readfds);
      if (clients[i] > max_fd) {
        max_fd = clients[i];
      }
    }
    // attend l'activité de l'une des sockets, timeout est NULL pour qu'il attend
    select(max_fd + 1, &readfds, NULL, NULL, NULL);

    if (FD_ISSET(master_socket, &readfds)) {
      // Si c'est le master socket qui a des donnees, c'est une nouvele connexion.
      clients[nclients] = accept(master_socket, (struct sockaddr *)&address, (socklen_t *)&addrlen);
      
      char *recvbuffer1;  
      receive(clients[nclients], (void *)&recvbuffer1);           
      printf("%s est connecté\n", recvbuffer1);
      free(recvbuffer1);
      nclients++; 
    } 
    else {
      // Sinon, c'est un message d'un client
      for (int i = 0; i < nclients; i++) {
        if (FD_ISSET(clients[i], &readfds)) {
          char *buffer;
          size_t nbytes = receive(clients[i], (void *)&buffer);
          if (nbytes > 0) {  // fermé     
            for (unsigned int i = 0; i < nclients; i++){
              if (clients[i] != 0){ // envoie le message, qu'un client "x" a envoié, a tous les clients
                ssend(clients[i], buffer, nbytes);        
              }     
            }
            free(buffer);     
          }        
          else { // ferme le socket car le socket n'est readable 
            close(clients[i]);
            // On deplace le dernier socket a la place de libre pur ne pas faire de trou.
            clients[i] = clients[nclients - 1];
            nclients--;
          }
        }
      }
    }
  }
  
  
  return 0;
}
