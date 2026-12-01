#ifndef WAVE_H
#define WAVE_H

#pragma once
#include <queue>

class Wave {
public:
    class Command {
    public:
        enum CommandType { SPAWN_ZOMBIE, SPAWN_NPC, WAIT };
        Command(CommandType type, float duration = 0.0f) : type(type), duration(duration) {}

        CommandType type;
        float duration;
    };

    Wave(int zombies = 0, float cooldown = 1.0f) : zombies(zombies), cooldown(cooldown) {
        for (int i = 0; i < zombies; i++) {
            commands.push(Command(Command::SPAWN_ZOMBIE));
            if (i + 1 < zombies && cooldown > 0.0f) {
                commands.push(Command(Command::WAIT, cooldown));
            }
        }
    }

    void AddZombie(int count = 1) {
        for (int i = 0; i < count; i++) {
            commands.push(Command(Command::SPAWN_ZOMBIE));
            zombies++;
        }
    }

    void AddNPC(int count = 1) {
        for (int i = 0; i < count; i++) {
            commands.push(Command(Command::SPAWN_NPC));
        }
    }

    void AddWait(float duration) {
        if (duration > 0.0f) {
            commands.push(Command(Command::WAIT, duration));
        }
    }

    int zombies;
    float cooldown;
    std::queue<Command> commands;
};

#endif // WAVE_H
