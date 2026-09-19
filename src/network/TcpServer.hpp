#pragma once

class TcpServer{

  private:
    int server_fd;
    int port;
    void setup_socket();


  public:
    TcpServer(int port);

    ~TcpServer(); // destructer
    void start();
    
};
