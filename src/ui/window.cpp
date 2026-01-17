#include "window.hpp"


Window::Window(int height, int width, int y, int x, const std::string& title) : title_(title)
{
    win_ = newwin(height, width, y, x);
}


Window::~Window()
{
    if(win_)
        delwin(win_);
}


void Window::draw()
{
    box(win_, 0, 0);

    if(!title_.empty())
    {
        mvwprintw(win_, 0, 2, " %s ", title_.c_str());
    }
}


void Window::print(int y, int x, const std::string& text)
{
    mvwprintw(win_, y, x, "%s", text.c_str());
}


int Window::height()
{
    int h, w;
    getmaxyx(win_, h, w);

    return h;
}


int Window::width()
{
    int h, w;
    getmaxyx(win_, h, w);

    return w;
}


void Window::clear()
{
    werase(win_);
}


void Window::refresh()
{
    wrefresh(win_);
}


WINDOW* Window::raw()
{
    return win_;
}
