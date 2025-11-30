#include <gtest/gtest.h>

#include "dragon.h"
#include "frog.h"
#include "knight.h"
#include "fight_visitor.h"

class MockObserver : public IFightObserver {
public:
    bool fightObserved = false;
    std::shared_ptr<NPC> lastAttacker;
    std::shared_ptr<NPC> lastDefender;
    bool lastSuccess = false;

    void onFight(const std::shared_ptr<NPC>& attacker, 
                 const std::shared_ptr<NPC>& defender, 
                 bool success) override {
        fightObserved = true;
        lastAttacker = attacker;
        lastDefender = defender;
        lastSuccess = success;
    }
};

TEST(VisitorTest, FightRules) {
    // Правила боев для 13 варианта:
    // Жаба ест всех (включая жаб)
    // Рыцарь убивает драконов
    // Дракон убивает рыцарей

    auto dragon = std::make_shared<Dragon>("Dragon", 0, 0);
    auto frog = std::make_shared<Frog>("Frog", 0, 0);
    auto knight = std::make_shared<Knight>("Knight", 0, 0);

    // Жаба против дракона - жаба побеждает
    auto visitor1 = std::make_shared<FightVisitor>(frog);
    EXPECT_TRUE(dragon->accept(visitor1));

    // Жаба против рыцаря - жаба побеждает
    auto visitor2 = std::make_shared<FightVisitor>(frog);
    EXPECT_TRUE(knight->accept(visitor2));

    // Жаба против жабы - обе жабки умирают
    auto frog2 = std::make_shared<Frog>("Frog2", 0, 0);
    auto visitor3 = std::make_shared<FightVisitor>(frog);
    EXPECT_TRUE(frog2->accept(visitor3));

    // Рыцарь против дракона - рыцарь побеждает
    auto visitor4 = std::make_shared<FightVisitor>(knight);
    EXPECT_TRUE(dragon->accept(visitor4));

    // Дракон против рыцаря - дракон побеждает
    auto visitor5 = std::make_shared<FightVisitor>(dragon);
    EXPECT_TRUE(knight->accept(visitor5));

    // Дракон против дракона - ничья
    auto dragon2 = std::make_shared<Dragon>("Dragon2", 0, 0);
    auto visitor6 = std::make_shared<FightVisitor>(dragon);
    EXPECT_FALSE(dragon2->accept(visitor6));

    // Рыцарь против рыцаря - ничья
    auto knight2 = std::make_shared<Knight>("Knight2", 0, 0);
    auto visitor7 = std::make_shared<FightVisitor>(knight);
    EXPECT_FALSE(knight2->accept(visitor7));
}

TEST(VisitorTest, ObserverNotification) {
    auto frog = std::make_shared<Frog>("Frog", 0, 0);
    auto dragon = std::make_shared<Dragon>("Dragon", 0, 0);
    auto observer = std::make_shared<MockObserver>();

    auto visitor = std::make_shared<FightVisitor>(frog, observer);
    bool result = dragon->accept(visitor);

    EXPECT_TRUE(result);
    EXPECT_TRUE(observer->fightObserved);
    EXPECT_TRUE(observer->lastSuccess);
    EXPECT_EQ(observer->lastAttacker, frog);
    EXPECT_EQ(observer->lastDefender, dragon);
}

TEST(VisitorTest, VisitorAttacker) {
    auto knight = std::make_shared<Knight>("Knight", 0, 0);
    auto visitor = std::make_shared<FightVisitor>(knight);

    EXPECT_EQ(visitor->getAttacker(), knight);
}