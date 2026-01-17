#include "layout.hpp"
#include <ncurses.h>


Layout build_layout()
{
    Layout l{};
    getmaxyx(stdscr, l.H, l.W);

    l.left_w = l.W / 2;
    l.right_x = l.left_w;
    l.right_w = l.W - l.left_w;

    l.chat_h = l.H / 2;
    l.bottom_h = l.H - l.chat_h;

    l.map_w = l.right_w / 2;
    l.stats_w = l.right_w - l.map_w;

    return l;
}

