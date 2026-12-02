#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include <iostream>
#include <string>
#include <vector>

#include "Arena.hpp"
#include "CommandParser.hpp"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Arena arena;
    arena.addTarget("boss_1", 100);
    arena.addTarget("goblin_1", 40);

    std::vector<std::string> incoming_packets = {
        "ATTACK boss_1 35",
        "ATTACK goblin_1 50",
        "ATTACK dragon 10",        // цели нет -> должно вернуть ERR unknown target
        "HEAL boss_1 20",
        "ATTACK boss_1 -999"       // битый пакет -> отсечётся парсером
    };

    std::cout << "=== MINI-ARENA v0.1 (Multi-Target) ===\n\n";

    for (const auto& packet : incoming_packets) {
        auto cmd = parseCommand(packet);
        if (!cmd) {
            std::cout << "[PARSER ERR] Битый пакет: \"" << packet << "\"\n";
            continue;
        }

        std::string response = arena.execute(*cmd);
        std::cout << "[SERVER] " << response << "\n";
    }

    return 0;
}
