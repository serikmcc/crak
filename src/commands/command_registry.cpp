#include "command_registry.hpp"
#include "tokenize.hpp"
#include <algorithm>


void CommandRegistry::register_command(const std::string& name, const std::string& help, Handler handler)
{
    commands_[name] = Command{help, std::move(handler)};
}


void CommandRegistry::execute_line(const std::string& line, CommandContext& ctx) const
{
    auto tokens = tokenize(line);
    if (tokens.empty()) return;

    std::string cmd = tokens[0];
    std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::tolower);

    auto it = commands_.find(cmd);
    if (it == commands_.end())
    {
        if (ctx.game_log)
            ctx.game_log->push_back("[unk_cmd] Unknown command <" + cmd + ">");

        return;
    }

    Args args;
    if (tokens.size() > 1)
        args.assign(tokens.begin() + 1, tokens.end());

    it->second.handler(args, ctx);
}
