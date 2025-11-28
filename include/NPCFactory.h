#pragma once
#include "NPC.h"
#include <vector>
#include <memory>
#include <string>

class NPCFactory {
public:
    static std::shared_ptr<NPC> create_npc(const std::string& type, 
                                         const std::string& name, 
                                         int x, int y);
    
    static void save_to_file(const std::vector<std::shared_ptr<NPC>>& npcs, 
                           const std::string& filename);
    
    static std::vector<std::shared_ptr<NPC>> load_from_file(const std::string& filename);
};