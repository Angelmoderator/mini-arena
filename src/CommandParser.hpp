#pragma once

#include <optional>
#include <sstream>
#include <string>

struct Command {
    std::string action;
    std::string target;
    int value = 0;
};

inline std::optional<Command> parseCommand(const std::string& raw) {
    std::istringstream stream(raw);
    Command cmd;

    // TODO 1: Прочитай из stream три поля подряд: cmd.action, cmd.target и cmd.value.
    // Если чтение не удалось — верни std::nullopt.
    if (!(stream >> cmd.action >> cmd.target >> cmd.value))
      return std::nullopt;
    

    // TODO 2: Проверь, что в потоке не осталось мусора (как "abc" в "50abc" или лишнего слова):
    // объяви std::string extra; если (stream >> extra) сработал — верни std::nullopt.

    std::string extra;
    if (stream >> extra)
      return std::nullopt;
    

    // TODO 3: Проверь правила арены:
    // - cmd.action должен быть "ATTACK" или "HEAL"
    // - cmd.value должен быть строго больше 0
    // Если условие нарушено — верни std::nullopt.
    if (cmd.value > 0 && (cmd.action == "ATTACK" || cmd.action == "HEAL")){
      return cmd;
    }
      

    // TODO 4: Верни заполненную структуру cmd.
    return std::nullopt;
}
