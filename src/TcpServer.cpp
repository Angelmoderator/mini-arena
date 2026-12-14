#include "TcpServer.hpp"
#include "CommandParser.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <string>

TcpServer::TcpServer(uint16_t port, Arena& arena): port_(port), arena_(arena) {}
TcpServer::~TcpServer(){

  if (server_fd_ >= 0)
  close(server_fd_);
}

bool TcpServer::setupSocket(){
  server_fd_ = socket(AF_INET, SOCK_STREAM, 0);

  if (server_fd_ < 0) {
    int err = errno;
    std::cerr << "Socket error: " << err << " - " << std::strerror(err) << std::endl; 
    return false;
  }

  int opt = 1; // 1 = включить настройку (0 = выключить)
  if (setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    int err = errno;
    std::cerr << "setsockopt error: " << err << " - " << std::strerror(err) << '\n';
    close(server_fd_);
    server_fd_ = -1;
    return false;
  }

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port_);
  addr.sin_addr.s_addr = INADDR_ANY;

  int b = bind(server_fd_, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr));
  if (b < 0){
    int err = errno;
    std::cerr << "Bind error: " << err << " - " << std::strerror(err) << std::endl;
    close(server_fd_);
    server_fd_ = -1;
    return false;
  }

  if (listen(server_fd_, 5) < 0){
    int err = errno;
    std::cerr << "Listen error: " << err << " - " << std::strerror(err) << std::endl;
    close(server_fd_);
    server_fd_ = -1;
    return false;
  }
  std::cout << "Жду подключения на порту " << port_ << "\n";
  return true;
}

void TcpServer::run(){
    if (!setupSocket()) return;
    while(true){
      int client_fd = accept(server_fd_, nullptr, nullptr);
      if (client_fd < 0) {
        int err = errno;
        std::cerr << "Accept error: " << err << " - " << std::strerror(err) << std::endl;
        continue;
      }
      handleClient(client_fd);
    }
}

void TcpServer::handleClient(int client_fd){

    std::string in_buffer;
    bool client_alive = true;


    while(client_alive){

      char buffer[1024];
      
      ssize_t rec = recv(client_fd, buffer, sizeof(buffer), 0);
      if (rec == 0){
        std::cout << "Клиент отключился\n";
        break;
      }
      if (rec < 0) {
        int err = errno;
        std::cerr << "Error: " << err << " - " << std::strerror(err) << std::endl;
        break;
      }
      if (rec > 0) {
        in_buffer.append(buffer, static_cast<std::size_t>(rec));
        if (in_buffer.size() > 4096) {
          std::cout << "ваши сообщения неправильные: \n";
          break;
        }

        std::size_t pos = 0;
        while ((pos = in_buffer.find('\n')) != std::string::npos){
            std::string line = in_buffer.substr(0, pos);
            in_buffer.erase(0, pos + 1);

            if (!line.empty() && line.back() == '\r')
              line.pop_back();
    

            // 1. Готовим пустую строку для ответа клиенту
            std::string reply;

            // 2. Пытаемся разобрать команду. auto cmd — это std::optional<Command>
            auto cmd = parseCommand(line);
            if (!cmd) {
              // Команда кривая — не кикаем клиента, просто отвечаем ошибкой
              reply = "ERR bad command\n";
            } else {
              // Команда валидная — достаём её через *cmd, отдаём арене и добавляем '\n'
              reply = arena_.execute(*cmd) + "\n";
            } 
            std::cout << "Message: " << reply;
          

            // 3. Отправляем готовый reply обратно по сети
            ssize_t sent = send(client_fd, reply.data(), reply.size(), MSG_NOSIGNAL);
            if (sent < 0) {
              int err = errno;
              std::cerr << "Send error: " << err << " - " << std::strerror(err) << '\n';
              client_alive = false;
              break; // Если не смогли отправить — связь мертва, закрываем клиента
            }
        }
      }
    }
    close(client_fd);
} 
