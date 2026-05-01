#include "user.hpp"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>

// ─────────────────────────────────────────────
// Private helpers
// ─────────────────────────────────────────────

void User::applyEnemyStats(User &enemy, int baseHP, int randX) const
{
    enemy.currentHP    = (enemy.level * 15) + baseHP;
    enemy.ATK          = std::rand() % (((enemy.level * 10) / 2) - ((enemy.level * 8) / 2)) + (enemy.level * 8);
    enemy.currentXP    = std::rand() % ((enemy.level * 15) - (enemy.level * 10)) + (enemy.level * 10);
    enemy.critChance   = 10;
    enemy.wealth       = std::rand() % (((enemy.level * 100) + 100) - (enemy.level * 100)) + (enemy.level * 100);
}

int User::rollLevelOffset(int roll, std::vector<int> thresholds) const
{
    int offset = 0;
    for (int t : thresholds)
    {
        if (roll > t) offset++;
    }
    return offset;
}

// ─────────────────────────────────────────────
// Aesthetics / UI
// ─────────────────────────────────────────────

void User::loadingProfile()
{
    const std::vector<std::pair<std::string, std::string>> frames = {
        {"[---------]", "Loading Profile.   /// 0%"},
        {"[###------]", "Loading Profile..  /// 33%"},
        {"[######---]", "Loading Profile... /// 66%"},
        {"[#########]", "Finalizing..!      /// 99%"},
        {"[#########]", "Process complete.  /// 100%"},
    };

    for (size_t i = 0; i < frames.size(); ++i)
    {
        CLEAR();
        std::cout << frames[i].first << std::endl;
        std::cout << frames[i].second << std::endl;
        sleep(i == frames.size() - 1 ? 2 : 1);
    }
    CLEAR();
}

// ─────────────────────────────────────────────
// Class / character setup
// ─────────────────────────────────────────────

void User::setClass()
{
    struct ClassInfo {
        std::string name;
        std::string weapon;
        float ATK, DEF, EVA, LCK;
    };

    const std::vector<ClassInfo> classes = {
        {"Reaper",      "Thanatos' Scythe",    10, 7, 4, 5},
        {"Assassin",    "Corrupted Short Blade", 9, 4, 10, 4},
        {"Necromancer", "Hades' Sceptre",        7, 2, 4, 8},
    };

    std::cout << "Select your class by entering the corresponding number!" << std::endl;

    while (role != 1 && role != 2 && role != 3)
    {
        for (size_t i = 0; i < classes.size(); ++i)
            std::cout << "--> [" << (i + 1) << "] " << classes[i].name << std::endl;

        std::cout << "> ";
        std::cin >> role;
        std::cout << std::endl;

        if (role < 1 || role > 3)
            std::cout << "Please enter a valid number." << std::endl;
    }

    const ClassInfo &chosen = classes[role - 1];
    roleName = chosen.name;
    weapon   = chosen.weapon;
    ATK      = chosen.ATK;
    DEF      = chosen.DEF;
    EVA      = chosen.EVA;
    LCK      = chosen.LCK;
}

void User::showStats()
{
    std::string HP = std::to_string(currentHP) + "/" + std::to_string(totalHP);
    CLEAR();
    std::cout << "Name: "   << std::left << std::setw(10) << name;
    std::cout << "Class: "  << roleName  << std::endl;
    std::cout << "HP: "     << std::left << std::setw(12) << HP;
    std::cout << "Level: "  << std::left << std::setw(10) << level;
    std::cout << "XP: "     << currentXP << "/" << neededXP << std::endl;
    std::cout << std::endl;
    std::cout << "ATK: "    << std::left << std::setw(11) << ATK;
    std::cout << "Wealth: " << wealth << " UC" << std::endl;
    std::cout << "DEF: "    << std::left << std::setw(11) << DEF;
    std::cout << "Weapon: " << weapon << std::endl;
    std::cout << "EVA: "    << EVA    << std::endl;
    std::cout << "LCK: "    << LCK    << std::endl;
    std::cout << "-----------------------------------" << std::endl;
}

void User::levelUp()
{
    if (currentXP >= neededXP)
    {
        std::cout << "Nice job! You have leveled up!" << std::endl;
        level++;
        ATK     += 5;
        DEF     += 3;
        EVA     += 3;
        LCK     += 2;
        totalHP += 10;
        currentHP  = totalHP;
        currentXP -= neededXP;
        neededXP   = std::round(neededXP * 1.2f);
    }
    sleep(2);
    showStats();
}

// ─────────────────────────────────────────────
// Shop
// ─────────────────────────────────────────────

void User::openShop()
{
    std::cout << "Welcome to the Underworld shop, Lucifer's Deals!\n";
    std::cout << "Here are the available items up for purchase.\n";
    std::cout << "Use numbers when purchasing please.\n";
    std::cout << "You only have a single chance to choose 1 item to purchase.\n\n";
}

void User::purchaseChoice(int shopChoice, int quantity,
                          std::vector<std::string> shopItems,
                          std::vector<int> itemPrice)
{
    while (shopChoice != 0 && shopChoice != 1 && shopChoice != 2)
    {
        std::cout << "[0] [" << shopItems[0] << "] \n";
        std::cout << "[1] [" << shopItems[1] << "] -- Health Restoration -- (restores 1/3 of max HP)\n";
        std::cout << "    Cost: " << itemPrice[1] << " UC\n";
        std::cout << "[2] [" << shopItems[2] << "] -- ATK Up -- (increases ATK by 1.5 for current battle)\n";
        std::cout << "    Cost: " << itemPrice[2] << " UC\n\n";
        std::cout << "What would you like to purchase?: ";
        std::cin >> shopChoice;
        std::cout << "\n";

        auto tryPurchase = [&](int slot) {
            std::cout << "How many of " << shopItems[slot] << " would you like to buy?: ";
            std::cin >> quantity;
            if (quantity >= 1)
            {
                if (wealth >= itemPrice[slot] * quantity)
                {
                    wealth -= itemPrice[slot] * quantity;
                    if (inventory[slot - 1] == shopItems[slot])
                        invQuantity[slot - 1] += quantity;
                    else
                    {
                        inventory[slot - 1]    = shopItems[slot];
                        invQuantity[slot - 1]  = quantity;
                    }
                    std::cout << "\nHere is your " << shopItems[slot] << " (x" << quantity << ").\n";
                }
                else
                    std::cout << "\nI'm afraid you do not have the required funds.\n";
            }
            else
                std::cout << "\nConsider visiting us again in the future.\n";
        };

        switch (shopChoice)
        {
        case 0:
            std::cout << "Consider visiting us again in the future.\n";
            sleep(2);
            showStats();
            break;
        case 1:
            tryPurchase(1);
            sleep(2);
            showStats();
            break;
        case 2:
            tryPurchase(2);
            sleep(2);
            showStats();
            break;
        default:
            std::cout << "Correctly choose an option.." << std::endl;
            sleep(1);
        }
    }
}

// ─────────────────────────────────────────────
// Enemy creation
// ─────────────────────────────────────────────

User User::createEnemy(bool underworldRealm, bool humanRealm, bool heavenRealm,
                       std::vector<std::string> possibleEnemiesDemon,
                       std::vector<std::string> possibleEnemiesHuman,
                       std::vector<std::string> possibleEnemiesHeaven)
{
    User enemy;
    int x = std::rand() % possibleEnemiesDemon.size();

    // Each realm shares the same enemy slot count, so we reuse x for the name pick.
    // Level scaling rules per enemy tier:
    //   Tier 1 (weakest) : enemy.level = player level
    //   Tier 2           : 50% chance level+1, else player level
    //   Tier 3           : majority level+1, rare level+2
    //   Tier 4 (boss-ish): majority level+2, rare level+3

    struct EnemyConfig {
        std::string name;
        int baseHP;    // flat HP added on top of level*15
        int rollMax;   // dice sides for level-offset roll
        std::vector<int> thresholds; // rollLevelOffset thresholds
        int xpBonus;   // extra XP added to wealth formula
        int wealthBonus;
    };

    // ── Demon Realm ──────────────────────────────────────────────────
    const std::vector<EnemyConfig> demonConfigs = {
        {"Skeleton", 5,  1, {},        0,  0},   // always player level
        {"Zombie",   0,  3, {2},       0,  0},   // roll 1-3: >2 → +1
        {"Ghoul",    0,  3, {1},       0,  0},   // roll 1-3: >1 → +1, else +2
        {"Devil",    0,  3, {1,3},     0,  0},   // roll 1-3: 1→+0, 2-3→+1, 4→+2
        {"Ogre",     0,  4, {1,1,1,4}, 0,  0},   // roll 1-4: 1→+0, 2-4→+2, 5→+3
    };

    // ── Human Realm ──────────────────────────────────────────────────
    const std::vector<EnemyConfig> humanConfigs = {
        {"Soldier",   5, 1, {},        0,  0},
        {"Sorcerer",  0, 3, {2},       0,  0},
        {"Goblin",    0, 3, {1},       0,  0},
        {"Exorcist",  0, 3, {1,3},     0,  0},
        {"Dragon",    0, 4, {1,1,1,4}, 0,  0},
    };

    // ── Heaven Realm ─────────────────────────────────────────────────
    const std::vector<EnemyConfig> heavenConfigs = {
        {"Angel",        5, 1, {},        0,   0},
        {"Seraph",       0, 3, {2},       0,   0},
        {"Fallen Angel", 0, 3, {1},       25,  50},  // bonus XP + wealth
        {"Cherubim",     0, 3, {1,3},     0,   0},
        {"Archangel",    0, 4, {1,1,1,4}, 0,   0},
    };

    auto applyConfig = [&](const std::vector<EnemyConfig> &configs, int idx) {
        const EnemyConfig &cfg = configs[idx];
        enemy.name = cfg.name;

        if (cfg.rollMax <= 1)
        {
            enemy.level = level; // tier-1: always player level
        }
        else
        {
            int roll       = std::rand() % cfg.rollMax + 1;
            enemy.level    = level + rollLevelOffset(roll, cfg.thresholds);
        }

        applyEnemyStats(enemy, cfg.baseHP, x);

        if (cfg.xpBonus)    enemy.currentXP += cfg.xpBonus;
        if (cfg.wealthBonus) enemy.wealth   += cfg.wealthBonus;
    };

    if (underworldRealm && !humanRealm && !heavenRealm)
        applyConfig(demonConfigs,  x < (int)demonConfigs.size()  ? x : 0);
    else if (!underworldRealm && humanRealm && !heavenRealm)
        applyConfig(humanConfigs,  x < (int)humanConfigs.size()  ? x : 0);
    else if (!underworldRealm && !humanRealm && heavenRealm)
        applyConfig(heavenConfigs, x < (int)heavenConfigs.size() ? x : 0);

    return enemy;
}

// ─────────────────────────────────────────────
// Battle
// ─────────────────────────────────────────────

void User::startBattle(User currentEnemy)
{
    std::cout << "You encountered a " << currentEnemy.name << "..!" << std::endl;
    sleep(3);
}

void User::enemyStats(User currentEnemy)
{
    std::string HP = std::to_string(currentEnemy.currentHP) + "/" +
                     std::to_string(currentEnemy.totalHP);
    std::cout << "Name: "  << currentEnemy.name  << std::endl;
    std::cout << "HP: "    << std::left << std::setw(12) << HP;
    std::cout << "Level: " << currentEnemy.level << std::endl;
    std::cout << std::endl;
    std::cout << "ATK: "   << currentEnemy.ATK   << std::endl;
    std::cout << "-----------------------------------" << std::endl;
    std::cout << std::endl;
}

void User::battleStats(User currentEnemy)
{
    CLEAR();
    showStats();
    enemyStats(currentEnemy);
}

void User::calcDamage()
{
    damageFormula = std::round((ATK * 2) * 0.90f);
    damage        = std::round(std::rand() % ((damageFormula + 10) - (damageFormula - 2)) + (damageFormula - 2));
}

void User::calcEnemyDamage(User &currentEnemy)
{
    currentEnemy.damageFormula = std::round((currentEnemy.ATK * 2) / 1.5f);
    currentEnemy.damage        = std::round(std::rand() % ((currentEnemy.damageFormula + 5) - (currentEnemy.damageFormula - 2)) + (currentEnemy.damageFormula - 2));
}

void User::displayBattleOptions()
{
    std::cout << "Option [1]: " << std::left << std::setw(7) << "Attack" << std::endl;
    std::cout << "Option [2]: " << std::left << std::setw(7) << "Guard"  << std::endl;
    std::cout << "Option [3]: " << std::left << std::setw(7) << "Escape" << std::endl;
    std::cout << std::endl;
}

void User::playerAttack(User &currentEnemy)
{
    std::cout << "You attacked using " << weapon << "." << std::endl;
    std::cout << "You dealt " << damage << " damage." << std::endl;
    currentEnemy.currentHP -= damage;
    sleep(2);
}

void User::enemyAttack(User &currentEnemy)
{
    std::cout << currentEnemy.name << " retaliated by attacking back." << std::endl;

    float reducedDamage = std::round(currentEnemy.damage - (DEF / 2));
    if (reducedDamage <= 0)
        currentEnemy.damage = 0;
    else
        currentEnemy.damage = reducedDamage;

    std::cout << currentEnemy.name << " made you lose " << currentEnemy.damage << " HP." << std::endl;
    currentHP -= currentEnemy.damage;
    sleep(2);
}

void User::battleGuard(User &currentEnemy)
{
    int x = std::rand() % (100 - 1) + 1;
    std::cout << "You braced yourself for the incoming attack.." << std::endl;
    sleep(1);

    if (x > (45 - LCK))
    {
        std::cout << "You managed to shrug off most of the damage from the " << currentEnemy.name << "." << std::endl;
        float blocked = currentEnemy.damage - DEF;
        currentEnemy.damage = (blocked <= 0) ? 0 : blocked;
        std::cout << "You only received " << currentEnemy.damage << " damage!" << std::endl;
    }
    else
    {
        std::cout << "The " << currentEnemy.name << " broke through your defense." << std::endl;
        std::cout << "You took " << currentEnemy.damage << " damage." << std::endl;
    }

    currentHP -= currentEnemy.damage;
    sleep(2);
}

void User::battleEscape(User &currentEnemy)
{
    int x = std::rand() % (100 - 1) + 1;
    std::cout << "You begin thinking of fleeing from this battle." << std::endl;
    sleep(1);

    if (x > (50 - LCK))
    {
        std::cout << "You found confidence in yourself and fled from the " << currentEnemy.name << "." << std::endl;
        currentEnemy.currentHP = 0;
        escaped = true;
    }
    else
    {
        std::cout << "You weren't able to shake off the " << currentEnemy.name << "." << std::endl;
        std::cout << "You remain in battle and took " << currentEnemy.damage
                  << " damage from the " << currentEnemy.name << "." << std::endl;
        currentHP -= currentEnemy.damage;
    }
    sleep(2);
}

void User::healthUnderZeroCheck(User &currentEnemy)
{
    if (currentHP < 0)           currentHP           = 0;
    if (currentEnemy.currentHP < 0) currentEnemy.currentHP = 0;
}

void User::battleRewardsifNoEscape(User &currentEnemy)
{
    if (currentEnemy.currentHP <= 0 && escaped == false)
    {
        std::cout << "+" << currentEnemy.currentXP << " XP" << std::endl;
        sleep(1);
        std::cout << "+" << currentEnemy.wealth << " UC" << std::endl;
        sleep(1);
        currentXP += currentEnemy.currentXP;
        wealth    += currentEnemy.wealth;
        levelUp();
        sleep(1);
    }
}

void User::battleRewardsifEscape(User &currentEnemy)
{
    if (currentEnemy.currentHP <= 0 && escaped == true)
        sleep(1);
}

void User::deathStatus()
{
    if (currentHP <= 0)
    {
        std::cout << "You died.." << std::endl;
        isDead = true;
    }
}

void User::battleCommands(User &currentEnemy, int input)
{
    calcDamage();
    calcEnemyDamage(currentEnemy);
    sleep(2);

    if (input != 1 && input != 2 && input != 3)
        input = 0;

    while (currentHP > 0 && currentEnemy.currentHP > 0)
    {
        while (input != 1 && input != 2 && input != 3)
        {
            displayBattleOptions();
            std::cout << "> ";
            std::cin >> input;
        }

        if (input == 1)
        {
            playerAttack(currentEnemy);
            if (currentEnemy.currentHP <= 0 || currentHP <= 0) break;
            enemyAttack(currentEnemy);
        }
        else if (input == 2)
        {
            battleGuard(currentEnemy);
        }
        else if (input == 3)
        {
            battleEscape(currentEnemy);
        }

        healthUnderZeroCheck(currentEnemy);
        battleStats(currentEnemy);
        input = 0;
    }

    battleRewardsifNoEscape(currentEnemy);
    battleRewardsifEscape(currentEnemy);
    deathStatus();
}