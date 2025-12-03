#include "../include/druid.hpp"
#include "../include/ork.hpp"
#include "../include/slaver.hpp"
#include "../include/npc.hpp"

Druid::Druid(std::string& name, int x, int y) : NPC(DruidType, name, x, y) {}
Druid::Druid(std::istream &is) : NPC(DruidType, is) {}
void Druid::print()
{
    std::cout << *this;
}

bool Druid::accept(std::shared_ptr<NPC> attacker) {
    FightVisitor visitor(attacker);
    return visitor.visit(std::static_pointer_cast<Druid>(shared_from_this()));
}

void Druid::save(std::ostream &os)
{
    os << "druid ";
    NPC::save(os);
}

bool Druid::fight(std::shared_ptr<Ork> other)
{
    fight_notify(other, false);
    return false;
}

bool Druid::fight(std::shared_ptr<Slaver> other)
{
    fight_notify(other, false);
    return false;
}

bool Druid::fight(std::shared_ptr<Druid> other)
{
    fight_notify(other, false);
    return false;
}

std::ostream &operator<<(std::ostream &os, Druid &druid)
{
    os << "druid: " << *static_cast<NPC *>(&druid) << std::endl;
    return os;
}