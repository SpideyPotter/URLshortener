#pragma once

#include <string>

struct ClientConnection{
  int fd;
  std::string request;  
};

class TcpServer{

  private:
    int server_fd;
    int port;
    void setup_socket();


  public:
    explicit TcpServer(int port);

    ~TcpServer(); // destructer

    TcpServer(const TcpServer&) = delete;// copy constructor is not allowed . no two server ports can have same fd
    TcpServer& operator = (const TcpServer&) = delete;
    
    void start();
    ClientConnection accept_request();
    
};
