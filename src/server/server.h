#pragma once

#include <cstdint>

class Server {
public:
  Server() = default;
  ~Server();
  Server(const Server &) = delete; // owns a file descriptor
  Server &operator=(const Server &) = delete;

  bool start(std::uint16_t port);
  void run();
  void stop();

private:
  int serverSocket = -1;
  void handleClient(int clientSocket);
};
