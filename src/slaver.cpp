#include "../include/druid.hpp"
#include "../include/ork.hpp"
#include "../include/slaver.hpp"
#include "../include/npc.hpp"

Slaver::Slaver(std::string& name, int x, int y) : NPC(SlaverType, name, x, y) {}
Slaver::Slaver(std::istream &is) : NPC(SlaverType, is) {}
void Slaver::print()
{
    std::cout << *this;
}

bool Slaver::accept(std::shared_ptr<NPC> attacker) {
    FightVisitor visitor(attacker);
    return visitor.visit(std::static_pointer_cast<Slaver>(shared_from_this()));
}

void Slaver::save(std::ostream &os)
{
    os << "slaver ";
    NPC::save(os);
}

bool Slaver::fight(std::shared_ptr<Ork> other)
{
    fight_notify(other, false);
    return false;
}

bool Slaver::fight(std::shared_ptr<Slaver> other)
{
    fight_notify(other, false);
    return false;
}

bool Slaver::fight(std::shared_ptr<Druid> other)
{
    fight_notify(other, true);
    return true;
}

std::ostream &operator<<(std::ostream &os, Slaver &slaver)
{
    os << "slaver: " << *static_cast<NPC *>(&slaver) << std::endl;
    return os;
}