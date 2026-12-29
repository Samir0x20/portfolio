#include <signal.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <time.h>

#include "common.h"

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void check_signal(int signal_recu){ // fonction qui gere le signal CTRL-C
  if (signal_recu == SIGINT){
  	printf("\nSi vous voulez vous disconnecter. Appuyer sur CTRL-D.\n");  	
  }
}

void *recvv(void *socket_ptr){
  int sock = *((int*)socket_ptr);
  ssize_t nbytes = 1;
  
  while (nbytes > 0) {   
    pthread_mutex_lock(&mutex);   
    char *recvbuffer;
    nbytes = receive(sock, (void *)&recvbuffer); // reçoit le message
    
    if (nbytes > 0) {
      printf("%s", recvbuffer);
      memset(recvbuffer, 0, nbytes);
      free(recvbuffer);   
    } 
    else{
      close(sock);
      printf("\nVous avez été disconnecté\n");
      exit(0);
    }
    pthread_mutex_unlock(&mutex);         
  } 
  return NULL;
}

int main(int argc, char const *argv[]) {  
  
  if (argc != 4) {
    printf("les arguments sont incorrect\n");
    printf("format : ./client <pseudo> <ip_serveur> <port>\n");
    exit(0);
  }
  
  
  int sock = checked(socket(AF_INET, SOCK_STREAM, 0));
  struct sockaddr_in serv_addr;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(8080);
     
  // Conversion de string vers IPv4 ou IPv6 en binaire
  checked(inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr));
  size_t lenght = sizeof(argv[1]);
   
  checked(connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)));
  ssend(sock, (void *)argv[1], lenght );

  pthread_t thread_recv;
  pthread_create(&thread_recv, NULL, recvv, &sock);
   
  int len_message; // taille du message
  time_t Timestamp; // le temps
  len_message = 1024 - strlen(argv[1]) - 14;// taille message = 4 max, taille timestamp = 10 max
  char buffer[1024]; // contient le input
  ssize_t nbytes = 1; 
  signal(SIGINT, check_signal);
  char message_client[1024]= {""}; // message final
  char str_size[4]= " ";
  
  while (nbytes > 0) {
    if(fgets(buffer, len_message, stdin)){
      
      Timestamp = time(NULL);
      char *time1000 = ctime(&Timestamp)+11; 
      char *token = strtok(time1000, " ");
      size_t len = strlen(buffer);
        
        
      // la structure du message 
      // taille du input + temps + nom du client + message 
      snprintf(str_size, sizeof str_size, "%zu", len);
      strcat(message_client, str_size);
      strcat(message_client, "[");     
      strcat(message_client, token);
      strcat(message_client, "]");
      strcat(message_client, argv[1]);
      strcat(message_client, ":");
      strcat(message_client, buffer);
      strcat(message_client, "\0"); 
      // clear le input dans le terminal (pour une ligne)  
      printf("\033[A\r");
      printf("\33[2K\r");
      nbytes = ssend(sock, &message_client, strlen(message_client)); // ecrit le message dans le socket
      memset(message_client, 0, strlen(message_client)); // vide chaque emplacement d'une liste de char
    }
    else{ // si on appuie sur CTRL-D alors on sort du stdin
      shutdown(sock, SHUT_WR);
      printf("\nVous avez été disconnecté\n");
      exit(0);  
    }
  }
  
  return 0;
}
