#pragma once

#include <ncurses.h>
#include <string>


class Window
{
    public:
        Window(int height, int width, int y, int x, const std::string& title);
        ~Window();

        void print(int y, int x, const std::string& text);
        int height();
        int width();
        void draw();
        void clear();
        void refresh();

        WINDOW* raw(); // escape hatch... rarely used since prohibition was lifted.
    
    private:
        WINDOW* win_;
        std::string title_;
};
