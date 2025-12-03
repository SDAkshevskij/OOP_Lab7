#pragma once
#include "npc.hpp"

struct Ork : public NPC
{
    Ork(std::string& name, int x, int y);
    Ork(std::istream &is);

    void print() override;
    void save(std::ostream &os) override;

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Druid> other) override;
    bool fight(std::shared_ptr<Ork> other) override;
    bool fight(std::shared_ptr<Slaver> other) override;
    friend std::ostream &operator<<(std::ostream &os, Ork &ork);

    static constexpr NPCParams PARAMS{20, 10};

    const NPCParams& params() const override { return PARAMS; }
};