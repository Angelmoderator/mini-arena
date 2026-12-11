#pragma once

#include <algorithm>
#include <string>
#include <unordered_map>

#include "CommandParser.hpp"

class Arena {
private:
    std::unordered_map<std::string, int> targets_;

public:
  void addTarget(const std::string& name, int hp) {
        targets_[name] = hp;
    }

    std::string execute(const Command& cmd) {
        // TODO 1: Найди цель cmd.target в таблице targets_ через targets_.find(cmd.target).
        // Если it == targets_.end() — верни строку "ERR unknown target".

        auto it = targets_.find(cmd.target);
        if (it == targets_.end()) return "ERR unknown target";

        // TODO 2: Если cmd.action == "ATTACK":
        // уменьши HP цели (it->second) на cmd.value, но не ниже 0 (используй std::max(0, ...)).
        // Верни строку формата: "HIT " + cmd.target + " HP_LEFT " + std::to_string(it->second)
        if (cmd.action == "ATTACK"){
          it->second = std::max(0, it->second - cmd.value);
          return "HIT " + cmd.target + " HP_LEFT " + std::to_string(it->second);
        }

        // TODO 3: Если cmd.action == "HEAL":
        // прибавь cmd.value к it->second.
        // Верни строку формата: "HEALED " + cmd.target + " HP_LEFT " + std::to_string(it->second)

        if (cmd.action == "HEAL"){
          it->second += cmd.value; 
          return "HEALED " + cmd.target + " HP_LEFT " + std::to_string(it->second);
        }


        return "ERR unknown action";
    }
};
