#pragma once
#include "npc.hpp"

struct Druid : public NPC
{
    Druid(std::string& name, int x, int y);
    Druid(std::istream &is);

    void print() override;
    void save(std::ostream &os) override;

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Druid> other) override;
    bool fight(std::shared_ptr<Ork> other) override;
    bool fight(std::shared_ptr<Slaver> other) override;
    friend std::ostream &operator<<(std::ostream &os, Druid &druid);

    static constexpr NPCParams PARAMS{10, 10};

    const NPCParams& params() const override { return PARAMS; }
};