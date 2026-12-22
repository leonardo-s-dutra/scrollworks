#include "core/Player.h"

#include "core/Room.h"

#include <utility>

namespace sw {

Player::Player(QString name)
    : m_name(std::move(name))
{
}

bool Player::canSee() const
{
    return m_location && m_location->isLit(m_inventory);
}

} // namespace sw
