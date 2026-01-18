#pragma once

#include <string>
#include <vector>



struct NPC
{
    enum class NpcState {
        Idle,
        Hostile,
        Distracted,
        Wounded,
        Embarrassed
    };

    std::string name;                   // The name of the NPC
    std::string role;                   // Title / Job / the thing they are / the thing they do.
    std::string location_pointer;       // Current location the NPC is located at
    
    NpcState n_state = NpcState::Idle;

    std::vector<std::string> equipment;
    std::string current_activity;
    std::vector<std::string> environment_modifiers;

    // Interface hooks (implementation lives in NPC.cpp)
    std::string look() const;
};
