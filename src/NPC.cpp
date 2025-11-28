#include "NPC.h"

Orc::Orc(const std::string& name, int x, int y) : name(name), x(x), y(y) {}

std::string Orc::get_type() const { 
    return "Orc"; 
}

std::string Orc::get_name() const { 
    return name; 
}

int Orc::get_x() const { 
    return x; 
}

int Orc::get_y() const { 
    return y; 
}

bool Orc::can_attack(const std::string& target_type) const { 
    if (target_type == "Druid") {
        return true;
    }
    return false;
}

Squirrel::Squirrel(const std::string& name, int x, int y) : name(name), x(x), y(y) {}

std::string Squirrel::get_type() const { 
    return "Squirrel"; 
}

std::string Squirrel::get_name() const { 
    return name; 
}

int Squirrel::get_x() const { 
    return x; 
}

int Squirrel::get_y() const { 
    return y; 
}

bool Squirrel::can_attack(const std::string& target_type) const { 
    return false; // Белки за мир
}

Druid::Druid(const std::string& name, int x, int y) : name(name), x(x), y(y) {}

std::string Druid::get_type() const { 
    return "Druid"; 
}

std::string Druid::get_name() const { 
    return name; 
}

int Druid::get_x() const { 
    return x; 
}

int Druid::get_y() const { 
    return y; 
}

bool Druid::can_attack(const std::string& target_type) const { 
    if (target_type == "Squirrel") {
        return true;
    }
    return false;
}