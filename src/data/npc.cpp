#include "npc.hpp"

#include <sstream>


std::string NPC::look() const
{
    std::ostringstream out;

    // Identity first
    out << name;

    // Next check to see if they have a role.
    if (!role.empty())
    {
        out << ", " << role;
    }

    out << ".\n";

    // State based behavior cues
    switch (state)
    {
        case NpcState::Idle:
            if (!current_activity.empty())
            {
                out << name << " is " << current_activity << ".\n";
            }

            break;
        case NpcState::Hostile:
            out << name << " eyes you with a stink-eye like you have never seen before.\n";
            break;
        case NpcState::Distracted:
            out << name << " seems a tad distracted, attention pulled elsewhere, fidgeting.\n";
            break;
        case NpcState::Wounded:
            out << name << " is obviously wounded and moves with caution and tenderness.\n";
            break;
        case NpcState::Embarrassed:
            out << name << " avoids eye contact, clearly embarrassed... extremely.\n";
            break;
    }

    // Check their equipment and print out
    if (!equipment.empty())
    {
        out << "They are carrying ";

        for (size_t i = 0; i < equipment.size(); ++i)
        {
            out << equipment[i];

            if (i + 1 < equipment.size())
            {
                out << ", ";
            }
        }

        out << ".\n";
    }

    // Check for any environment_modifiers
    for (const auto& mod : environment_modifiers)
    {
        out << mod << "\n";
    }

    return out.str();
}
