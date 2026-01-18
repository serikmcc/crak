#pragma once

#include <string>
#include <vector>


struct Room
{
    std::string id;
    std::string name;
    std::string description;
    std::vector<std::string> npcs;
};


inline const Room& get_room(const std::string& id)
{
    static Room archive_hall {
        "archive_hall",
        "The Archive Hall",
        "Dusty shelves rise to the ceiling. The air hums softly with dormant magic.",
        { "The Archivist", "A nervous Courier" }
    };

    return archive_hall;
}

