#include <gtest/gtest.h>
#include <sstream>
#include "npc_factory.h"

TEST(FactoryTest, CreateNPC) {
    auto dragon = NPCFactory::create(NpcType::Dragon, "TestDragon", 10, 20);
    auto frog = NPCFactory::create(NpcType::Frog, "TestFrog", 30, 40);
    auto knight = NPCFactory::create(NpcType::Knight, "TestKnight", 50, 60);

    EXPECT_NE(dragon, nullptr);
    EXPECT_NE(frog, nullptr);
    EXPECT_NE(knight, nullptr);

    EXPECT_EQ(dragon->getType(), "Dragon");
    EXPECT_EQ(frog->getType(), "Frog");
    EXPECT_EQ(knight->getType(), "Knight");
}

TEST(FactoryTest, Serialization) {
    auto dragon = NPCFactory::create(NpcType::Dragon, "TestDragon", 10, 20);

    std::stringstream ss;
    NPCFactory::save(dragon, ss);

    auto loaded = NPCFactory::create(ss);

    EXPECT_NE(loaded, nullptr);
    EXPECT_EQ(loaded->getType(), "Dragon");
    EXPECT_EQ(loaded->getName(), "TestDragon");
    EXPECT_EQ(loaded->getX(), 10);
    EXPECT_EQ(loaded->getY(), 20);
}

TEST(FactoryTest, InvalidType) {
    std::stringstream ss("InvalidType Name 1 2");
    auto npc = NPCFactory::create(ss);
    EXPECT_EQ(npc, nullptr);
}