#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <iomanip>
#include <sstream>
#include <iostream>

#include <string.h>
#include "hashmap.hpp"
#include "pack109.hpp"



/*std::vector<u8> encrypt(std::vector<u8> data, u8 key) {
  std::vector<u8> encrypted_data;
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
}*/
std::vector<u8> binary_to_hex(const std::vector<u8>& input) {
    std::vector<u8> output;
    std::ostringstream oss;
    oss << std::hex << std::uppercase << std::setfill('0');
    for (const auto& byte : input) {
        oss << std::setw(2) << static_cast<int>(byte);
        std::string byte_str = oss.str();
        output.push_back(std::stoul(byte_str, nullptr, 16));
        oss.str("");
    }
    return output;
}
std::vector<u8> hex_to_binary(const std::vector<u8>& input) {
    std::vector<u8> output;
    std::istringstream iss;
    iss >> std::hex;
    for (size_t i = 0; i < input.size(); i += 2) {
        u32 hex_byte = (input[i] << 8) | input[i+1];
        u8 binary_byte = static_cast<u8>(hex_byte);
        output.push_back(binary_byte);
    }
    return output;
}

int main( int argc, char *argv[] ) {
   int sockfd, newsockfd, portno;
   socklen_t clilen;
   std::vector<u8> buffer(256);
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
   portno = 8081;
   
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

   while(1){
      std::vector<u8> buffer(256);
      /* Accept actual connection from the client */
      newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
      printf("New connection with [:: 1]:%d\n",portno);
	
   if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
   }
   
   /* If connection is established then start communicating */
   bzero(buffer.data(),256);
   n = read( newsockfd,buffer.data(),255);
   
   printf("------------------------------\n");
   printf("Reading %d bytes\n",n);
   
   
  
  for (size_t i = 0; i <buffer.size(); i++) {
    buffer[i] = buffer[i] ^ 42;
  }
  buffer = binary_to_hex(buffer);
 
 
   if (buffer[3] == 0x04) {
      const char* my_string = "document.txt";
      
      struct File file = pack109::deserialize_file(buffer);
      printf("Received File: %s\n",my_string);
      hm.insert(file.name,file);
      

    
   }else{
       const char* my_string1 = "document.txt";
      printf("Received Request: %s\n",my_string1);
      struct Request request = pack109::deserialize_request(buffer);
      
      if(hm.contains(request.name)){
        buffer = pack109::serialize(hm.get(request.name));
        buffer = hex_to_binary(buffer);
        for (size_t i = 0; i <buffer.size(); i++) {
    buffer[i] = buffer[i] ^ 42;
  }

      }

   }

   
   
   
   
   if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
   }
   
  // printf("Here is the message: %s\n",buffer);
   
   /* Write a response to the client */
   n = write(newsockfd,buffer.data(),buffer.size());
   
   
   
   if (n < 0) {
      perror("ERROR writing to socket");
      exit(1);
      }

   printf("Terminating connection with [:: 1]:%d\n",portno);
   printf("Connection terminated.\n");
   }
      
   return 0;
   
}

/*void decrypt(vector<u8> &data) {
    u8 key = 42;
    for (auto& byte : data) {
        byte ^= key;
    }
}*/


