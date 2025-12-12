#include "fight_visitor.h"
#include "dragon.h"
#include "frog.h"
#include "knight.h"

FightVisitor::FightVisitor(const std::shared_ptr<NPC>& attacker, 
                          const std::shared_ptr<IFightObserver>& observer)
    : attacker(attacker), observer(observer) {}

bool FightVisitor::visit(const std::shared_ptr<Dragon>& defender) {
    std::string attackerType = attacker->getType();
    bool success = false;
    
    if (attackerType == "Dragon") {
        success = false;
    } else if (attackerType == "Frog") {
        success = true;
    } else if (attackerType == "Knight") {
        success = true;
    }
    
    if (observer) {
        observer->onFight(attacker, defender, success);
    }
    
    return success;
}

bool FightVisitor::visit(const std::shared_ptr<Frog>& defender) {
    std::string attackerType = attacker->getType();
    bool success = false;
    
    if (attackerType == "Dragon") {
        success = false;
    } else if (attackerType == "Frog") {
        success = true;
    } else if (attackerType == "Knight") {
        success = false;
    }
    
    if (observer) {
        observer->onFight(attacker, defender, success);
    }
    
    return success;
}

bool FightVisitor::visit(const std::shared_ptr<Knight>& defender) {
    std::string attackerType = attacker->getType();
    bool success = false;
    
    if (attackerType == "Dragon") {
        success = true;
    } else if (attackerType == "Frog") {
        success = true;
    } else if (attackerType == "Knight") {
        success = false;
    }
    
    if (observer) {
        observer->onFight(attacker, defender, success);
    }
    
    return success;
}