#include "NPCFactory.h"
#include <fstream>
#include <iostream>

std::shared_ptr<NPC> NPCFactory::create_npc(const std::string& type, const std::string& name, int x, int y) {
    if (type == "Orc") {
        return std::make_shared<Orc>(name, x, y);
    }
    if (type == "Squirrel") {
        return std::make_shared<Squirrel>(name, x, y);
    }
    if (type == "Druid") {
        return std::make_shared<Druid>(name, x, y);
    }
    return nullptr;
}

void NPCFactory::save_to_file(const std::vector<std::shared_ptr<NPC>>& npcs, const std::string& filename) {
    std::ofstream file(filename);
    for (auto& npc : npcs) {
        file << npc->get_type() << " " << npc->get_name() << " " 
             << npc->get_x() << " " << npc->get_y() << "\n";
    }
    std::cout << "Saved " << npcs.size() << " NPCs to " << filename << std::endl;
}

std::vector<std::shared_ptr<NPC>> NPCFactory::load_from_file(const std::string& filename) {
    std::vector<std::shared_ptr<NPC>> result;
    std::ifstream file(filename);
    std::string type;
    std::string name;
    int x;
    int y;
    
    while (file >> type >> name >> x >> y) {
        auto npc = create_npc(type, name, x, y);
        if (npc) {
            result.push_back(npc);
        }
    }
    std::cout << "Loaded " << result.size() << " NPCs from " << filename << std::endl;
    return result;
}