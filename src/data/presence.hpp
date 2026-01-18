// This data is currently faked -- network connectivity will be passed through
// here so the Player can see other online players.
#pragma once

#include <string>
#include <vector>


struct PresenceEntry
{
    std::string name;
    std::string status;
};


inline std::vector<PresenceEntry> get_presence_list()
{
    // Heres that fake data we was talking about up top, ya know?
    return {
        { "F4ngb0n3", "Active" },
        { "Archivist", "Idle" },
        { "???", "AFK" }
    };
}
