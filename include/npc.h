#pragma once

#include <memory>
#include <string>
#include <vector>

class FightVisitor;
class IFightObserver;

class NPC : public std::enable_shared_from_this<NPC>
{
protected:
    std::string name;
    int x, y;
    bool alive;
    
public:
    NPC(const std::string& name, int x, int y);
    virtual ~NPC() = default;
    
    virtual bool accept(const std::shared_ptr<FightVisitor>& attacker) = 0;
    
    virtual bool fight(const std::shared_ptr<class Dragon>& other) = 0;
    virtual bool fight(const std::shared_ptr<class Frog>& other) = 0;
    virtual bool fight(const std::shared_ptr<class Knight>& other) = 0;
    
    std::string getName() const { return name; }
    int getX() const { return x; }
    int getY() const { return y; }
    bool isAlive() const { return alive; }
    void kill() { alive = false; }
    
    double distanceTo(const std::shared_ptr<NPC>& other) const;
    
    virtual std::string getType() const = 0;
    
    void subscribe(const std::shared_ptr<IFightObserver>& observer);
    void fightNotify(const std::shared_ptr<NPC>& defender, bool win);
    
private:
    std::vector<std::shared_ptr<IFightObserver>> observers;
};

using NPCPtr = std::shared_ptr<NPC>;