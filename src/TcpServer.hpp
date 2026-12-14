#pragma once
#include <cstdint>
#include "Arena.hpp"

class TcpServer{
public:
  TcpServer(uint16_t port, Arena& arena);
  ~TcpServer();

  TcpServer(const TcpServer&) = delete;
  TcpServer& operator=(const TcpServer&) = delete;

  void run();

private:
  bool setupSocket();
  void handleClient(int client_fd_);

  uint16_t port_;
  Arena& arena_;
  int server_fd_ = -1;
};
