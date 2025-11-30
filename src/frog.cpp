#include "frog.h"
#include "dragon.h"
#include "knight.h"

Frog::Frog(const std::string& name, int x, int y) : NPC(name, x, y) {}

bool Frog::accept(const std::shared_ptr<FightVisitor>& attacker) {
    return attacker->visit(shared_from_this());
}

bool Frog::fight(const std::shared_ptr<Dragon>& other) {
    (void)other;
    return true;
}

bool Frog::fight(const std::shared_ptr<Frog>& other) {
    (void)other;
    return true;
}

bool Frog::fight(const std::shared_ptr<Knight>& other) {
    (void)other;
    return true;
}