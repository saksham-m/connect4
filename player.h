#pragma once

#include <string>
#include "disc.h"

class Player {
public:
    Player(std::string name, Disc disc);

    const std::string& name() const;
    Disc disc() const;

private:
    std::string m_name;
    Disc m_disc;
};
