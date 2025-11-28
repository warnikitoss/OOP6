#pragma once
#include <string>

class NPC {
public:
    virtual ~NPC() = default;
    virtual std::string get_type() const = 0;
    virtual std::string get_name() const = 0;
    virtual int get_x() const = 0;
    virtual int get_y() const = 0;
    virtual bool can_attack(const std::string& target_type) const = 0;
};

class Orc : public NPC {
    std::string name;
    int x;
    int y;
public:
    Orc(const std::string& name, int x, int y);
    std::string get_type() const override;
    std::string get_name() const override;
    int get_x() const override;
    int get_y() const override;
    bool can_attack(const std::string& target_type) const override;
};

class Squirrel : public NPC {
    std::string name;
    int x;
    int y;
public:
    Squirrel(const std::string& name, int x, int y);
    std::string get_type() const override;
    std::string get_name() const override;
    int get_x() const override;
    int get_y() const override;
    bool can_attack(const std::string& target_type) const override;
};

class Druid : public NPC {
    std::string name;
    int x;
    int y;
public:
    Druid(const std::string& name, int x, int y);
    std::string get_type() const override;
    std::string get_name() const override;
    int get_x() const override;
    int get_y() const override;
    bool can_attack(const std::string& target_type) const override;
};