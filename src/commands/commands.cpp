#include "command_registry.hpp"
#include "data/presence.hpp"
#include "data/rooms.hpp"
#include "data/npc.hpp"

#include <string>


void register_commands(CommandRegistry& registry)
{
    registry.register_command(
        "help",
        "List available commands",
        [](const CommandRegistry::Args&, CommandRegistry::CommandContext& ctx)
        {
            ctx.game_log->push_back("Available Commands:");
            ctx.game_log->push_back(" - help       : List game commands");
            ctx.game_log->push_back(" - say        : Say something");
            ctx.game_log->push_back(" - clear      : Clear the Game Action Window");
        }
    );

    registry.register_command(
        "say",
        "Say something (currently prints to game log; later routes to chat.",
        [](const CommandRegistry::Args& args, CommandRegistry::CommandContext& ctx)
        {
            if (!ctx.chat_log)
                return;

            if (args.empty())
            {
                if (ctx.game_log)
                    ctx.game_log->push_back("[syntax] Usage: say <message>");

                return;
            }

            std::string msg;
            for (size_t i = 0; i < args.size(); ++i)
            {
                if (i) msg += " ";
                msg += args[i];
            }

            ctx.chat_log->push_back("[you] " + msg);
        }
    );

    registry.register_command(
        "clear",
        "Clear the Game Action Window log",
        [](const CommandRegistry::Args&, CommandRegistry::CommandContext& ctx)
        {
            ctx.game_log->clear();
            ctx.game_log->push_back("[log cleared]");
        }
    );

    registry.register_command(
        "who",
        "List currently connected players near your location.",
        [](const CommandRegistry::Args&, CommandRegistry::CommandContext& ctx)
        {
            if (!ctx.chat_log) return;

            auto players = get_presence_list();

            ctx.chat_log->push_back("Players Online:");

            for (const auto& p : players)
            {
                ctx.chat_log->push_back(" - " + p.name + " (" + p.status + ")");
            }
        }
    );

    registry.register_command(
        "look",
        "Examine your surroundings",
        [](const CommandRegistry::Args& args, CommandRegistry::CommandContext& ctx)
        {
            if (!ctx.game_log) return;

            if (args.empty())
            {
                const Room& room = get_room(ctx.current_room_id);

                ctx.game_log->push_back(room.name);
                ctx.game_log->push_back(room.description);
                ctx.game_log->push_back("");

                if (!room.npcs.empty())
                {
                    ctx.game_log->push_back("You see:");
                    for (const auto& npc : room.npcs)
                        ctx.game_log->push_back(" - " + npc);
                }
            }
            else
            {
                std::string target = args[1];
                ctx.game_log->push_back("You look at " + target);
            }
        }
    );
}
