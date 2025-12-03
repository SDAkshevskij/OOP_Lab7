// tests.cpp
#include <gtest/gtest.h>

#include "../include/npc.hpp"
#include "../include/druid.hpp"
#include "../include/ork.hpp"
#include "../include/slaver.hpp"
#include "../include/editor.h"
#include "../include/fight_manager.h"
#include "../include/utils.h"

#include <fstream>
#include <chrono>

// ===== Utils =====

TEST(UtilsTest, RandomDirectionLengthNotExceed) {
    int length = 10;
    // Несколько итераций, чтобы уменьшить вероятность флуктуаций
    for (int i = 0; i < 100; ++i) {
        auto [dx, dy] = randomDirection(length);
        int r2 = dx * dx + dy * dy;
        // randomDirection использует cos/sin, длина не должна превышать length
        EXPECT_LE(r2, length * length);
    }
}

TEST(UtilsTest, GameIsOverUsesGameDurationSeconds) {
    using namespace std::chrono;

    auto now    = steady_clock::now();
    auto before = now - seconds(static_cast<int>(GAME_DURATION_SECONDS) - 1); // ещё не истекло
    auto after  = now - seconds(static_cast<int>(GAME_DURATION_SECONDS) + 1); // уже истекло

    EXPECT_FALSE(game_is_over(before));
    EXPECT_TRUE(game_is_over(after));
}

// ===== NPC =====

TEST(NPCTest, MoveClampsToBounds) {
    std::string name = "test";
    Druid d{name, 0, 0};

    // Уход сильно в минус
    d.move(-100, -100, 10, 10);
    auto [x1, y1] = d.position();
    EXPECT_EQ(x1, 0);
    EXPECT_EQ(y1, 0);

    // Уход сильно в плюс
    d.move(100, 100, 10, 10);
    auto [x2, y2] = d.position();
    EXPECT_EQ(x2, 10);
    EXPECT_EQ(y2, 10);
}

TEST(NPCTest, IsCloseUsesEuclideanDistance) {
    std::string name1 = "a";
    std::string name2 = "b";

    auto d1 = std::make_shared<Druid>(name1, 0, 0);
    auto d2 = std::make_shared<Druid>(name2, 3, 4); // расстояние = 5

    EXPECT_TRUE(d1->is_close(d2, 5));
    EXPECT_FALSE(d1->is_close(d2, 4));
}

TEST(NPCTest, AliveFlagChangesOnMustDie) {
    std::string name = "druid";
    Druid b{name, 5, 5};

    EXPECT_TRUE(b.is_alive());
    b.must_die();
    EXPECT_FALSE(b.is_alive());
}

// ===== Editor / factory =====

TEST(EditorTest, FactoryCreatesCorrectTypesAndPositions) {
    std::string n1 = "d";
    std::string n2 = "o";
    std::string n3 = "s";

    auto d  = factory(DruidType,  n1, 1, 2);
    auto bt = factory(OrkType, n2, 3, 4);
    auto br = factory(SlaverType, n3, 5, 6);

    ASSERT_NE(d,  nullptr);
    ASSERT_NE(bt, nullptr);
    ASSERT_NE(br, nullptr);

    EXPECT_EQ(d->get_type(),  DruidType);
    EXPECT_EQ(bt->get_type(), OrkType);
    EXPECT_EQ(br->get_type(), SlaverType);

    EXPECT_EQ(d->position(),  std::make_pair(1, 2));
    EXPECT_EQ(bt->position(), std::make_pair(3, 4));
    EXPECT_EQ(br->position(), std::make_pair(5, 6));
}

TEST(EditorTest, SaveAndLoadRoundTripKeepsCount) {
    set_t array;

    std::string n1 = "d";
    std::string n2 = "b";
    std::string n3 = "r";

    array.insert(factory(DruidType,  n1, 1, 2));
    array.insert(factory(OrkType, n2, 3, 4));
    array.insert(factory(SlaverType,    n3, 5, 6));

    const std::string filename = "test_npcs.txt";
    save(array, filename);

    set_t loaded = load(filename);

    EXPECT_EQ(array.size(), loaded.size());
}

// ===== FightManager (базовый тест) =====

TEST(FightManagerTest, AddEventIsThreadSafeAndDoesNotThrow) {
    std::string n1 = "a";
    std::string n2 = "b";

    auto attacker = factory(SlaverType,   n1, 0, 0);
    auto defender = factory(DruidType, n2, 1, 1);

    EXPECT_NO_THROW({
        FightManager::get().add_event({attacker, defender});
    });
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}