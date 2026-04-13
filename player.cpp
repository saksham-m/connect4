#include "player.h"

Player::Player(std::string name, Disc disc)
    : m_name(std::move(name)), m_disc(disc) {}

const std::string& Player::name() const {
    return m_name;
}

Disc Player::disc() const {
    return m_disc;
}
