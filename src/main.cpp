#include "Arena.hpp"
#include "TcpServer.hpp"

int main() {
    Arena arena;
    arena.addTarget("boss_1", 100);
    arena.addTarget("goblin_1", 40);

    TcpServer server(8080, arena);
    server.run();

    return 0;
}
