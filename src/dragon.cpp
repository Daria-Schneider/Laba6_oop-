#include "dragon.h"
#include "frog.h"
#include "knight.h"

Dragon::Dragon(const std::string& name, int x, int y) : NPC(name, x, y) {}

bool Dragon::accept(const std::shared_ptr<FightVisitor>& attacker) {
    return attacker->visit(shared_from_this());
}

bool Dragon::fight(const std::shared_ptr<Dragon>& other) {
    (void)other;
    return false;
}

bool Dragon::fight(const std::shared_ptr<Frog>& other) {
    (void)other;
    return false;
}

bool Dragon::fight(const std::shared_ptr<Knight>& other) {
    (void)other;
    return true;
}