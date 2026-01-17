#include <ncurses.h>
#include <vector>
#include "ui/window.hpp"
#include "layout/layout.hpp"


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

    std::vector<std::string> game_log;
    std::string input;

    // Temporary Main loop...
    int ch{};
    while((ch = getch()) != 'q')
    {
        if (ch == KEY_BACKSPACE || ch == 127)
        {
            if (!input.empty())
            {
                input.pop_back();
            }
        }
        else if (ch == '\n')
        {
            if (!input.empty())
                game_log.push_back(">> " + input);

            input.clear();
        }
        else if (isprint(ch))
        {
            input.push_back(static_cast<char>(ch));
        }

        game.clear();
        game.draw();

        int log_y = 1;
        int max_log_lines = input_y - 1;

        int start = game_log.size() > max_log_lines ? game_log.size() - max_log_lines : 0;

        for (int i = start; i < game_log.size(); ++i)
        {
            game.print(log_y++, 2, game_log[i]);
        }

        game.print(input_y, 2, "$ " + input);
        game.refresh();
    }

    endwin();                   // End curses mode
    return 0;
}
