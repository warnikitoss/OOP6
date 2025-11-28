#include <gtest/gtest.h>
#include <cmath>
#include "NPC.h"
#include "NPCFactory.h"
#include "Observer.h"

bool in_range(const NPC& a, const NPC& b, double range) {
    double dx = a.get_x() - b.get_x();
    double dy = a.get_y() - b.get_y();
    double distance = std::sqrt(dx * dx + dy * dy);
    return distance <= range;
}

class NPCTest : public ::testing::Test {
protected:
    void SetUp() override {
        orc = std::make_shared<Orc>("Grom", 10, 20);
        squirrel = std::make_shared<Squirrel>("Nutty", 30, 40);
        druid = std::make_shared<Druid>("Malfurion", 50, 60);
    }

    std::shared_ptr<NPC> orc;
    std::shared_ptr<NPC> squirrel;
    std::shared_ptr<NPC> druid;
};

TEST_F(NPCTest, NPCCreation) {
    EXPECT_EQ(orc->get_type(), "Orc");
    EXPECT_EQ(orc->get_name(), "Grom");
    EXPECT_EQ(orc->get_x(), 10);
    EXPECT_EQ(orc->get_y(), 20);

    EXPECT_EQ(squirrel->get_type(), "Squirrel");
    EXPECT_EQ(squirrel->get_name(), "Nutty");
    EXPECT_EQ(squirrel->get_x(), 30);
    EXPECT_EQ(squirrel->get_y(), 40);
}

TEST_F(NPCTest, AttackRules) {
    EXPECT_TRUE(orc->can_attack("Druid"));
    EXPECT_FALSE(orc->can_attack("Orc"));
    EXPECT_FALSE(orc->can_attack("Squirrel"));

    EXPECT_FALSE(squirrel->can_attack("Orc"));
    EXPECT_FALSE(squirrel->can_attack("Squirrel"));
    EXPECT_FALSE(squirrel->can_attack("Druid"));

    EXPECT_TRUE(druid->can_attack("Squirrel"));
    EXPECT_FALSE(druid->can_attack("Orc"));
    EXPECT_FALSE(druid->can_attack("Druid"));
}

TEST(NPCFactoryTest, CreateNPC) {
    auto orc = NPCFactory::create_npc("Orc", "Thrall", 100, 200);
    EXPECT_NE(orc, nullptr);
    EXPECT_EQ(orc->get_type(), "Orc");
    EXPECT_EQ(orc->get_name(), "Thrall");

    auto squirrel = NPCFactory::create_npc("Squirrel", "Acorn", 150, 250);
    EXPECT_NE(squirrel, nullptr);
    EXPECT_EQ(squirrel->get_type(), "Squirrel");

    auto unknown = NPCFactory::create_npc("Dragon", "Deathwing", 0, 0);
    EXPECT_EQ(unknown, nullptr);
}

TEST(NPCFactoryTest, SaveLoad) {
    std::vector<std::shared_ptr<NPC>> original_npcs = {
        std::make_shared<Orc>("Azog", 1, 2),
        std::make_shared<Squirrel>("Chip", 3, 4),
        std::make_shared<Druid>("Tyrande", 5, 6)
    };

    const std::string filename = "test_save.txt";
    NPCFactory::save_to_file(original_npcs, filename);

    auto loaded_npcs = NPCFactory::load_from_file(filename);
    ASSERT_EQ(loaded_npcs.size(), original_npcs.size());

    for (size_t i = 0; i < original_npcs.size(); ++i) {
        EXPECT_EQ(loaded_npcs[i]->get_type(), original_npcs[i]->get_type());
        EXPECT_EQ(loaded_npcs[i]->get_name(), original_npcs[i]->get_name());
        EXPECT_EQ(loaded_npcs[i]->get_x(), original_npcs[i]->get_x());
        EXPECT_EQ(loaded_npcs[i]->get_y(), original_npcs[i]->get_y());
    }

    std::remove(filename.c_str());
}

TEST(ObserverTest, ConsoleObserver) {
    ConsoleObserver observer;
    testing::internal::CaptureStdout();
    observer.on_kill("Test kill message");
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "Test kill message\n");
}

TEST(DistanceTest, InRange) {
    auto npc1 = std::make_shared<Orc>("Test1", 0, 0);
    auto npc2 = std::make_shared<Orc>("Test2", 3, 4);
    
    EXPECT_TRUE(in_range(*npc1, *npc2, 5.1));
    EXPECT_FALSE(in_range(*npc1, *npc2, 4.9));
}

TEST(DistanceTest, SamePosition) {
    auto npc1 = std::make_shared<Orc>("Test1", 10, 10);
    auto npc2 = std::make_shared<Orc>("Test2", 10, 10);
    
    EXPECT_TRUE(in_range(*npc1, *npc2, 1.0));
}

TEST(DistanceTest, FarAway) {
    auto npc1 = std::make_shared<Orc>("Test1", 0, 0);
    auto npc2 = std::make_shared<Orc>("Test2", 100, 100);
    
    EXPECT_FALSE(in_range(*npc1, *npc2, 50.0));
    EXPECT_TRUE(in_range(*npc1, *npc2, 150.0));
}