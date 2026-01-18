#pragma once

#include <string>
#include <vector>
#include <functional>
#include <unordered_map>


class CommandRegistry
{
    public:
        using Args = std::vector<std::string>;

        struct CommandContext
        {
            // Add pointers / references here as systems come online:
            // GameState* game = nullptr;
            // NetworkClient* net = nullptr;
            // PlayerID sender{};
            std::string current_room_id = "";
            std::vector<std::string>* game_log = nullptr;
            std::vector<std::string>* chat_log = nullptr;
        };

        using Handler = std::function<void(const Args&, CommandContext&)>;

        void register_command(const std::string& name, const std::string& help, Handler handler);

        void execute_line(
            const std::string& line,
            CommandContext& ctx
        ) const;
        
    private:
        struct Command
        {
            std::string help;
            Handler handler;
        };

        std::unordered_map<std::string, Command> commands_;
};
