#pragma once


struct Layout
{
    int H, W;

    int left_w;
    int right_x;
    int right_w;

    int chat_h;
    int bottom_h;

    int map_w;
    int stats_w;
};

Layout build_layout();
