#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "CommandParser.hpp"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    int boss_hp = 100;

    std::vector<std::string> incoming_packets = {
        "ATTACK boss_1 35",
        "ATTACK boss_1 -999",      // читерский урон -> отклонить
        "HEAL boss_1 20",
        "ATTACK boss_1 50abc",     // мусор в числе -> отклонить
        "DANCE boss_1 10",         // неизвестная команда -> отклонить
    "ATTACK boss_1 90"
    };

    std::cout << "=== MINI-ARENA v0.1 | Босс HP: " << boss_hp << " ===\n\n";

    for (const auto& packet : incoming_packets) {
        auto cmd = parseCommand(packet);
        if (!cmd) {
            std::cout << "[ОТКЛОНЕНО] Битый пакет: \"" << packet << "\"\n";
            continue;
        }

        if (cmd->action == "ATTACK") {
            boss_hp = std::max(0, boss_hp - cmd->value);
            std::cout << "[УДАР] " << cmd->target << " получил " << cmd->value
                      << " урона (HP: " << boss_hp << ")\n";
        } else if (cmd->action == "HEAL") {
            boss_hp += cmd->value;
            std::cout << "[ХИЛ]  " << cmd->target << " восстановил " << cmd->value
                      << " HP (HP: " << boss_hp << ")\n";
        }
    }

    std::cout << "\nИтог боя: " << (boss_hp == 0 ? "БОСС ПОВЕРЖЕН!" : "Босс выжил.") << "\n";
    return 0;
}
