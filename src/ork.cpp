#include "../include/druid.hpp"
#include "../include/ork.hpp"
#include "../include/slaver.hpp"
#include "../include/npc.hpp"

Ork::Ork(std::string& name, int x, int y) : NPC(OrkType, name, x, y) {}
Ork::Ork(std::istream &is) : NPC(OrkType, is) {}
void Ork::print()
{
    std::cout << *this;
}

bool Ork::accept(std::shared_ptr<NPC> attacker) {
    FightVisitor visitor(attacker);
    return visitor.visit(std::static_pointer_cast<Ork>(shared_from_this()));
}

void Ork::save(std::ostream &os)
{
    os << "ork ";
    NPC::save(os);
}

bool Ork::fight(std::shared_ptr<Ork> other)
{
    fight_notify(other, true);
    return true;
}

bool Ork::fight(std::shared_ptr<Slaver> other)
{
    fight_notify(other, true);
    return true;
}

bool Ork::fight(std::shared_ptr<Druid> other)
{
    fight_notify(other, true);
    return true;
}

std::ostream &operator<<(std::ostream &os, Ork &ork)
{
    os << "ork: " << *static_cast<NPC *>(&ork) << std::endl;
    return os;
}