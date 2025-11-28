#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <cmath>
#include "NPC.h"
#include "NPCFactory.h"
#include "Observer.h"

void print_npcs(const std::vector<std::shared_ptr<NPC>>& npcs) {
    std::cout << "\n=== NPC List ===" << std::endl;
    for (size_t i = 0; i < npcs.size(); ++i) {
        auto& npc = npcs[i];
        std::cout << i + 1 << ". " << npc->get_type() << " '" << npc->get_name() 
                  << "' at (" << npc->get_x() << ", " << npc->get_y() << ")" << std::endl;
    }
    std::cout << "Total: " << npcs.size() << " NPCs\n" << std::endl;
}

bool in_range(const NPC& a, const NPC& b, double range) {
    double dx = a.get_x() - b.get_x();
    double dy = a.get_y() - b.get_y();
    double distance = std::sqrt(dx * dx + dy * dy);
    return distance <= range;
}

void start_battle(std::vector<std::shared_ptr<NPC>>& npcs, double range, std::vector<Observer*>& observers) {
    std::cout << "\n=== BATTLE START (range: " << range << ") ===" << std::endl;
    
    std::vector<std::shared_ptr<NPC>> npcs_to_remove;
    std::vector<std::string> kill_log;
    
    for (auto& attacker : npcs) {
        for (auto& target : npcs) {
            if (attacker == target) {
                continue;
            }
            
            if (attacker->can_attack(target->get_type()) && in_range(*attacker, *target, range)) {
                bool already_marked = false;
                for (auto& marked : npcs_to_remove) {
                    if (marked == target) {
                        already_marked = true;
                        break;
                    }
                }
                
                if (!already_marked) {
                    std::string kill_message = attacker->get_type() + " " + attacker->get_name() + 
                                             " killed " + target->get_type() + " " + target->get_name();
                    kill_log.push_back(kill_message);
                    npcs_to_remove.push_back(target);
                }
            }
        }
    }
    
    for (auto& kill : kill_log) {
        for (auto observer : observers) {
            observer->on_kill(kill);
        }
    }
    
    for (auto& to_remove : npcs_to_remove) {
        auto it = std::find(npcs.begin(), npcs.end(), to_remove);
        if (it != npcs.end()) {
            npcs.erase(it);
        }
    }
    
    std::cout << "Battle finished. " << npcs_to_remove.size() << " NPCs killed." << std::endl;
    std::cout << npcs.size() << " NPCs survived." << std::endl;
}

int main() {
    std::vector<std::shared_ptr<NPC>> npcs;
    std::vector<Observer*> observers = {new ConsoleObserver(), new FileObserver()};
    
    std::cout << "Dungeon Editor Commands:" << std::endl;
    std::cout << "add <type> <name> <x> <y>  - Add NPC" << std::endl;
    std::cout << "print                      - Show all NPCs" << std::endl;
    std::cout << "save <filename>            - Save to file" << std::endl;
    std::cout << "load <filename>            - Load from file" << std::endl;
    std::cout << "battle <range>             - Start battle" << std::endl;
    std::cout << "exit                       - Exit program" << std::endl;
    
    std::string command;
    while (true) {
        std::cout << "\n> ";
        std::cin >> command;
        
        if (command == "add") {
            std::string type;
            std::string name;
            int x;
            int y;
            std::cin >> type >> name >> x >> y;
            
            if (x < 0 || x > 500 || y < 0 || y > 500) {
                std::cout << "Error: Coordinates must be between 0 and 500!" << std::endl;
                continue;
            }
            
            auto npc = NPCFactory::create_npc(type, name, x, y);
            if (npc) {
                npcs.push_back(npc);
                std::cout << "Added " << type << " '" << name << "' at (" << x << ", " << y << ")" << std::endl;
            } else {
                std::cout << "Error: Unknown NPC type '" << type << "'" << std::endl;
            }
        }
        else if (command == "print") {
            print_npcs(npcs);
        }
        else if (command == "save") {
            std::string filename;
            std::cin >> filename;
            NPCFactory::save_to_file(npcs, filename);
        }
        else if (command == "load") {
            std::string filename;
            std::cin >> filename;
            npcs = NPCFactory::load_from_file(filename);
        }
        else if (command == "battle") {
            double range;
            std::cin >> range;
            start_battle(npcs, range, observers);
        }
        else if (command == "exit") {
            break;
        }
        else {
            std::cout << "Unknown command: " << command << std::endl;
        }
    }
    
    for (auto observer : observers) {
        delete observer;
    }
    std::cout << "Goodbye!" << std::endl;
    return 0;
}