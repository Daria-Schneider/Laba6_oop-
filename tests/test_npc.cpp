#include <gtest/gtest.h>

#include "npc.h"
#include "dragon.h"
#include "frog.h"
#include "knight.h"

TEST(NPCTest, Creation) {
    auto dragon = std::make_shared<Dragon>("Dragon1", 10, 20);
    auto frog = std::make_shared<Frog>("Frog1", 30, 40);
    auto knight = std::make_shared<Knight>("Knight1", 50, 60);

    EXPECT_EQ(dragon->getName(), "Dragon1");
    EXPECT_EQ(dragon->getType(), "Dragon");
    EXPECT_TRUE(dragon->isAlive());

    EXPECT_EQ(frog->getType(), "Frog");
    EXPECT_EQ(knight->getType(), "Knight");
}

TEST(NPCTest, Distance) {
    auto npc1 = std::make_shared<Dragon>("Dragon1", 0, 0);
    auto npc2 = std::make_shared<Dragon>("Dragon2", 3, 4);

    EXPECT_NEAR(npc1->distanceTo(npc2), 5.0, 0.001);
}

TEST(NPCTest, KillMethod) {
    auto dragon = std::make_shared<Dragon>("Dragon1", 0, 0);
    EXPECT_TRUE(dragon->isAlive());

    dragon->kill();
    EXPECT_FALSE(dragon->isAlive());
}

TEST(NPCTest, DistanceToNull) {
    auto dragon = std::make_shared<Dragon>("Dragon1", 0, 0);
    double distance = dragon->distanceTo(nullptr);
    EXPECT_EQ(distance, 0.0);
}