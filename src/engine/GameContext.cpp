#include "engine/GameContext.h"

namespace sw {

GameContext::GameContext(World& world, Player& player, IConsole& console)
    : m_world(world)
    , m_player(player)
    , m_console(console)
{
}

} // namespace sw
