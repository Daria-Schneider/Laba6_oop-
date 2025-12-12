#include "npc.h"
#include "observer.h"
#include <cmath>

NPC::NPC(const std::string& name, int x, int y) 
    : name(name), x(x), y(y), alive(true) {}

double NPC::distanceTo(const std::shared_ptr<NPC>& other) const {
    if (!other) return 0;
    int dx = x - other->x;
    int dy = y - other->y;
    return std::sqrt(dx * dx + dy * dy);
}

void NPC::subscribe(const std::shared_ptr<IFightObserver>& observer) {
    observers.push_back(observer);
}

void NPC::fightNotify(const std::shared_ptr<NPC>& defender, bool win) {
    for (auto& observer : observers) {
        observer->onFight(shared_from_this(), defender, win);
    }
}