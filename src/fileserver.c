#include <stdio.h>
#include <stdlib.h>

#include <netdb.h>
#include <netinet/in.h>

#include <string.h>
#include "hashmap.h"
#include "pack109.hpp"

int main( int argc, char *argv[] ) {
   int sockfd, newsockfd, portno, clilen;
   vector<u8> buffer[256];
   struct sockaddr_in serv_addr, cli_addr;
   int  n;
   HashMap hm;
   
   /* First call to socket() function */
   sockfd = socket(AF_INET, SOCK_STREAM, 0);
   
   if (sockfd < 0) {
      perror("ERROR opening socket");
      exit(1);
   }
   
   /* Initialize socket structure */
   bzero((char *) &serv_addr, sizeof(serv_addr));
   portno = 5001;
   
   serv_addr.sin_family = AF_INET;
   serv_addr.sin_addr.s_addr = INADDR_ANY;
   serv_addr.sin_port = htons(portno);
   
   /* Now bind the host address using bind() call.*/
   if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
      perror("ERROR on binding");
      exit(1);
   }
      
   /* Now start listening for the clients, here process will
      * go in sleep mode and will wait for the incoming connection
   */
   
   listen(sockfd,5);
   printf("Server listening on: localhost:%d\n",portno);
   clilen = sizeof(cli_addr);

   while(true){
      /* Accept actual connection from the client */
      newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
	
   if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
   }
   
   /* If connection is established then start communicating */
   bzero(buffer,256);
   n = read( newsockfd,buffer,255 );
   //decrypt(buffer);
   encrypt(buffer, 42)
   if (buffer[3] == 0x04) {
      struct File file = pack109::deserialize_file(buffer);
      hm.insert(file.name,file)

    
   }
   else{
      
   }

   }
   
   
   
   if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
   }
   
   printf("Here is the message: %s\n",buffer);
   
   /* Write a response to the client */
   n = write(newsockfd,"I got your message",18);
   
   if (n < 0) {
      perror("ERROR writing to socket");
      exit(1);
   }
      
   return 0;
   
}

/*void decrypt(vector<u8> &data) {
    u8 key = 42;
    for (auto& byte : data) {
        byte ^= key;
    }
}*/

vector<u8> encrypt(vector<u8> data, u8 key) {
  vector<u8> encrypted_data;
  for (u8 element : data) {
    // Convert hex element to integer
    int value = stoi(string(1, element), nullptr, 16);
    // XOR with key
    value ^= key;
    // Convert back to hex element
    string hex_value = to_hex_string(value);
    // Add to encrypted data
    encrypted_data.push_back(hex_value[0]);
  }
  return encrypted_data;
}

string to_hex_string(int value) {
  stringstream ss;
  ss << std::hex << value;
  return ss.str();
}
