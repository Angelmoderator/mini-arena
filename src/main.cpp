#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>

#include "Arena.hpp"
#include "CommandParser.hpp"

int main() {

  Arena arena;
  arena.addTarget("boss_1", 100);
  arena.addTarget("goblin_1", 40);

  // создаём пустой сокет 
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);


  if (server_fd < 0) {
    int err = errno;
    std::cerr << "Socket error: " << err << " - " << std::strerror(err) << std::endl;
    return 1;
  }

  int opt = 1; // 1 = включить настройку (0 = выключить)
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    int err = errno;
    std::cerr << "setsockopt error: " << err << " - " << std::strerror(err) << '\n';
    close(server_fd);
    return 1;
  }

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = INADDR_ANY;

  int b = bind(server_fd, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr));
  if (b < 0){
    int err = errno;
    std::cerr << "Bind error: " << err << " - " << std::strerror(err) << std::endl;
    close(server_fd);
    return 1;
  }

  if (listen(server_fd, 5) < 0){
    int err = errno;
    std::cerr << "Listen error: " << err << " - " << std::strerror(err) << std::endl;
    close(server_fd);
    return 1;
  }

  std::cout << "Жду подключения на порту 8080\n";

  while(true){
    int client_fd = accept(server_fd, nullptr, nullptr);
    if (client_fd < 0) {
      int err = errno;
      std::cerr << "Accept error: " << err << " - " << std::strerror(err) << std::endl;
      continue;
    }

    while(true){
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
        std::string packet(buffer, rec);
        std::cout << "Message: " << packet;

        // 1. Готовим пустую строку для ответа клиенту
        std::string reply;

        // 2. Пытаемся разобрать команду. auto cmd — это std::optional<Command>
        auto cmd = parseCommand(packet);
        if (!cmd) {
          // Команда кривая — не кикаем клиента, просто отвечаем ошибкой
          reply = "ERR bad command\n";
        } else {
          // Команда валидная — достаём её через *cmd, отдаём арене и добавляем '\n'
          reply = arena.execute(*cmd) + "\n";
        }

        // 3. Отправляем готовый reply обратно по сети
        ssize_t sent = send(client_fd, reply.data(), reply.size(), 0);
        if (sent < 0) {
          int err = errno;
          std::cerr << "Send error: " << err << " - " << std::strerror(err) << '\n';
          break; // Если не смогли отправить — связь мертва, закрываем клиента
        }
      }
    }
    close(client_fd);
  }
  
  close(server_fd);

  return 0;
}
