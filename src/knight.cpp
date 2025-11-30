#include "knight.h"
#include "dragon.h"
#include "frog.h"

Knight::Knight(const std::string& name, int x, int y) : NPC(name, x, y) {}

bool Knight::accept(const std::shared_ptr<FightVisitor>& attacker) {
    return attacker->visit(shared_from_this());
}

bool Knight::fight(const std::shared_ptr<Dragon>& other) {
    (void)other;
    return true;
}

bool Knight::fight(const std::shared_ptr<Frog>& other) {
    (void)other;
    return false;
}

bool Knight::fight(const std::shared_ptr<Knight>& other) {
    (void)other;
    return false;
}