#include "server/server.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <cerrno>
#include <cstdio>
#include <iostream>

Server::~Server() { stop(); }

bool Server::start(std::uint16_t port) {
  serverSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (serverSocket < 0) {
    std::perror("socket");
    return false;
  }

  // Allows an immediate restart while old connections sit in TIME_WAIT.
  int yes = 1;
  if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) <
      0) {
    std::perror("setsockopt");
    stop();
    return false;
  }

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);                   // network byte order
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // localhost only

  if (bind(serverSocket, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) <
      0) {
    std::perror("bind");
    stop();
    return false;
  }
  if (listen(serverSocket, SOMAXCONN) < 0) {
    std::perror("listen");
    stop();
    return false;
  }

  std::cout << "Listening on http://127.0.0.1:" << port << std::endl;
  return true;
}

void Server::run() {
  while (serverSocket >= 0) {
    int client = accept(serverSocket, nullptr, nullptr);
    if (client < 0) {
      if (errno == EINTR || errno == ECONNABORTED)
        continue;
      std::perror("accept");
      break;
    }
    handleClient(client);
    close(client);
  }
}

void Server::handleClient(int clientSocket) {
  // Without this, one silent client blocks every other client forever.
  timeval timeout{};
  timeout.tv_sec = 10;
  if (setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, &timeout,
                 sizeof(timeout)) < 0) {
    std::perror("setsockopt");
    return;
  }

  char buffer[4096];
  while (true) {
    ssize_t n = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (n > 0) {
      std::cout << "--- " << n << " bytes ---\n";
      std::cout.write(buffer, n); // not null-terminated
      std::cout.flush();
    } else if (n == 0) {
      std::cout << "client disconnected" << std::endl;
      return;
    } else if (errno != EINTR) {
      if (errno == EAGAIN || errno == EWOULDBLOCK)
        std::cout << "client timed out" << std::endl;
      else
        std::perror("recv");
      return;
    }
  }
}

void Server::stop() {
  if (serverSocket >= 0) {
    close(serverSocket);
    serverSocket = -1;
  }
}
