#include "fight_visitor.h"
#include "observer.h"
#include "dragon.h"
#include "frog.h"
#include "knight.h"

FightVisitor::FightVisitor(const std::shared_ptr<NPC>& attacker, const std::shared_ptr<IFightObserver>& observer)
    : attacker(attacker), observer(observer) {}

bool FightVisitor::visit(const std::shared_ptr<Dragon>& defender) {
    bool success = attacker->fight(defender);
    if (observer) {
        observer->onFight(attacker, defender, success);
    }
    return success;
}

bool FightVisitor::visit(const std::shared_ptr<Frog>& defender) {
    bool success = attacker->fight(defender);
    if (observer) {
        observer->onFight(attacker, defender, success);
    }
    return success;
}

bool FightVisitor::visit(const std::shared_ptr<Knight>& defender) {
    bool success = attacker->fight(defender);
    if (observer) {
        observer->onFight(attacker, defender, success);
    }
    return success;
}