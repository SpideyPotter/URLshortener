#include "TcpServer.hpp"
#include <iostream>
#include <cerrno>
#include <sys/_endian.h>
#include <sys/_types/_socklen_t.h>
#include <unistd.h>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string>

TcpServer::TcpServer(int port) : server_fd(-1),port(port){
  // constructor parameters delegated smoothly
}

TcpServer::~TcpServer() {    // implemented RAII
  if(server_fd != -1 ){
    close(server_fd);
  }
}

void  TcpServer::setup_socket(){
  server_fd = socket(AF_INET, SOCK_STREAM, 0);

  if(server_fd == -1){
    std::cerr<<"Socket not created \n"
             <<std::strerror(errno)
             <<'\n';
    return;
  }

  // give it address
  sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(port);
  server_address.sin_addr.s_addr=INADDR_ANY;

  if(bind(server_fd, reinterpret_cast<sockaddr *>(&server_address), sizeof(server_address)) == -1 ){
    std::cerr<<"Failed to bind"
             <<std::strerror(errno)
               <<'\n';
    return;
  }
  std::cout<<"Bound to port :"<<port<<'\n';


  if(listen(server_fd,10)){ // 10 connnections wait in the connnection queue
    std::cerr<<"Listen failed"<<std::strerror(errno)<<'\n';
    return;    
  }
}


 void TcpServer::start() {

    setup_socket();

  }

ClientConnection  TcpServer::accept_request() {

    sockaddr_in client_address{};

    socklen_t client_size =
        sizeof(client_address);

    int client_fd = accept(
        server_fd,
        reinterpret_cast<sockaddr*>(&client_address),
        &client_size
    );

    if (client_fd == -1) {

        std::cerr
            << "Accept failed: "
            << std::strerror(errno)
            << '\n';

        return {-1,""};
    }

    std::cout << "Client connected\n";


    char buffer[4096];

    ssize_t bytes_received = recv(
        client_fd,
        buffer,
        sizeof(buffer) - 1,
        0
    );

    if (bytes_received <= 0) {

        close(client_fd);

        return {-1,""};
    }

    buffer[bytes_received] = '\0';

    std::string request(
        buffer,
        bytes_received
    );

    return{client_fd,request};
}
