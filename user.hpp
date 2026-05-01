#pragma once
#include <iostream>
#include <string>
#include <vector>

// performs sleep in seconds, independent of platform
#ifdef _WIN32
    #include <windows.h>
    #define sleep(x) Sleep((x) * 1000)
#else
    #include <unistd.h>
#endif

// clears console, independent of platform
#ifdef _WIN32
    #define CLEAR() system("cls")
#else
    #define CLEAR() system("clear")
#endif

class User
{
public:
    // Inventory
    std::vector<std::string> inventory;
    std::vector<int> invQuantity;

    // Identity
    std::string name;
    std::string gender;
    std::string weapon;
    std::string roleName;
    int role;

    // Health
    int currentHP;
    int totalHP;

    // Combat stats
    float ATK;
    float DEF;
    float EVA;
    float LCK;
    float critChance;
    int damageFormula;
    float damage;

    // Progression
    int level;
    float currentXP;
    float neededXP;
    int wealth; // Underworld Coppers

    // State flags
    bool escaped;
    bool isDead;

    // Setup
    void setClass();
    void levelUp();
    void showStats();
    void loadingProfile();
    void setGender();

    // Shop
    void openShop();
    void purchaseChoice(int shopChoice, int quantity,
                        std::vector<std::string> shopItems,
                        std::vector<int> itemPrice);

    // Enemy creation
    User createEnemy(bool underworldRealm, bool humanRealm, bool heavenRealm,
                     std::vector<std::string> possibleEnemiesDemon,
                     std::vector<std::string> possibleEnemiesHuman,
                     std::vector<std::string> possibleEnemiesHeaven);

    // Battle
    void startBattle(User currentEnemy);
    void enemyStats(User currentEnemy);
    void battleStats(User currentEnemy);
    void battleCommands(User &currentEnemy, int input);
    void calcDamage();
    void calcEnemyDamage(User &currentEnemy);
    void displayBattleOptions();
    void playerAttack(User &currentEnemy);
    void enemyAttack(User &currentEnemy);
    void battleGuard(User &currentEnemy);
    void battleEscape(User &currentEnemy);
    void healthUnderZeroCheck(User &currentEnemy);
    void battleRewardsifNoEscape(User &currentEnemy);
    void battleRewardsifEscape(User &currentEnemy);
    void deathStatus();

private:
    // Helper: configure a freshly created enemy's stats based on its level
    void applyEnemyStats(User &enemy, int baseHP, int randX) const;

    // Helper: roll a level offset based on a random roll and thresholds
    // thresholds: list of (roll > threshold) -> level += 1 increments
    int rollLevelOffset(int roll, std::vector<int> thresholds) const;
};