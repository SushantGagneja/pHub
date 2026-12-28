#include "server/server.h"

#include <iostream>
#include <string>

int main(int argc, char *argv[]) {
  int port = 8080;

  if (argc != 1) {
    bool ok = argc == 3 && std::string(argv[1]) == "--port";
    if (ok) {
      try {
        std::size_t used = 0;
        std::string value = argv[2];
        port = std::stoi(value, &used);
        ok = used == value.size() && port >= 1 && port <= 65535;
      } catch (const std::exception &) {
        ok = false;
      }
    }
    if (!ok) {
      std::cerr << "usage: " << argv[0] << " [--port 1-65535]\n";
      return 1;
    }
  }

  Server server;
  if (!server.start(static_cast<std::uint16_t>(port)))
    return 1;
  server.run();
}
