#include <ncurses.h>
#include <vector>
#include <chrono>

#include "ui/window.hpp"
#include "layout/layout.hpp"
#include "commands/command_registry.hpp"


constexpr const char* GAME_VERSION = "0.0.1";
void register_commands(CommandRegistry&);
auto start_time = std::chrono::steady_clock::now();

// This will be moved to GameState upon creation...
std::string current_room_id = "archive_hall";


std::string format_uptime(std::chrono::steady_clock::time_point start)
{
    using namespace std::chrono;

    auto elapsed = duration_cast<seconds>(steady_clock::now() - start);

    int h = elapsed.count() / 3600;
    int m = (elapsed.count() % 3600) / 60;
    int s = elapsed.count() % 60;

    char buf[32];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", h, m, s);
    
    return buf;
}


int main()
{
    initscr();                  // Start the curses mode
    cbreak();                   // Disable line buffering
    noecho();                   // Don't echo keypresses
    keypad(stdscr, TRUE);       // Enable special keys
    curs_set(0);                // Hide cursor
    refresh();

    Layout l = build_layout();

    Window game(
        l.H,
        l.left_w,
        0,
        0, 
        " Game Action "
    );

    int input_y = game.height() - 2;

    Window chat(
        l.chat_h,
        l.left_w,
        0,
        l.right_x,
        " Global Chat "
    );

    Window map(
        l.bottom_h,
        l.map_w,
        l.chat_h,
        l.right_x,
        " Region Map "
    );

    Window stats(
        l.bottom_h,
        l.stats_w,
        l.chat_h,
        l.right_x + l.map_w,
        " Stats "
    );

    // Refresh all...
    game.draw();
    chat.draw();
    map.draw();
    stats.draw();

    game.refresh();
    chat.refresh();
    map.refresh();
    stats.refresh();

    // Setup the game log, chat log, and other context info that needs
    // to be passed throughout the gamespace.
    std::vector<std::string> game_log;
    std::vector<std::string> chat_log;
    std::string input;

    CommandRegistry registry;
    register_commands(registry);
    CommandRegistry::CommandContext cmd_ctx;

    cmd_ctx.current_room_id = current_room_id;
    cmd_ctx.game_log = &game_log;
    cmd_ctx.chat_log = &chat_log;

    // Temporary Main loop...
    timeout(100);

    while(true)
    {
        int ch = getch();

        if (ch == 'q')
            break;

        if (ch == KEY_BACKSPACE || ch == 127)
        {
            if (!input.empty())
            {
                input.pop_back();
            }
        }
        else if (ch == '\n')
        {
            registry.execute_line(input, cmd_ctx);
            input.clear();
        }
        else if (ch != ERR && isprint(ch))
        {
            input.push_back(static_cast<char>(ch));
        }

        // Game segment of the main
        game.clear();
        game.draw();

        int log_y = 1;
        int max_log_lines = input_y - 1;

        int gl_start = game_log.size() > max_log_lines ? game_log.size() - max_log_lines : 0;

        for (int i = gl_start; i < game_log.size(); ++i)
        {
            game.print(log_y++, 2, game_log[i]);
        }

        std::string input_prompt = "[v" + std::string(GAME_VERSION) + " | up " + format_uptime(start_time) + "] $ ";
        std::string display = input;

        game.print(input_y, 2, input_prompt + display + "_");
        game.refresh();

        // Chat segment of the main
        chat.clear();
        chat.draw();

        int chat_y = 1;
        int max_chat_lines = chat.height() - 2;

        int chat_start = chat_log.size() > max_chat_lines ? chat_log.size() - max_chat_lines : 0;

        for (int i = chat_start; i < chat_log.size(); ++i)
        {
            chat.print(chat_y++, 2, chat_log[i]);
        }

        chat.refresh();
    }

    // End ncurses...
    endwin();
    return 0;
}
