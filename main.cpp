#include "user.hpp"
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(std::time(0)); // seed RNG for random enemies each run

    // ── Realm flags (only one should be true at a time) ──────────────
    bool underworldRealm = true;
    bool humanRealm      = false;
    bool heavenRealm     = false;

    // ── Enemy pools ───────────────────────────────────────────────────
    std::vector<std::string> possibleEnemiesDemon  = {"Skeleton", "Zombie", "Ghoul", "Devil", "Ogre"};
    std::vector<std::string> possibleEnemiesHuman  = {"Soldier", "Sorcerer", "Goblin", "Exorcist", "Dragon"};
    std::vector<std::string> possibleEnemiesHeaven = {"Angel", "Seraph", "Fallen Angel", "Cherubim", "Archangel"};

    // ── Player setup ──────────────────────────────────────────────────
    User player;
    player.inventory    = {"", ""};
    player.invQuantity  = {0, 0};
    player.level        = 1;
    player.currentHP    = 100;
    player.totalHP      = player.currentHP;
    player.currentXP    = 0;
    player.neededXP     = 10;
    player.wealth       = 2500;
    player.critChance   = 5.0f + (player.LCK / 2);
    player.escaped      = false;
    player.isDead       = false;

    std::cout << "What is your name?: ";
    std::getline(std::cin, player.name);
    std::cout << std::endl;

    player.setClass();
    player.loadingProfile();
    player.showStats();

    // ── Shop ──────────────────────────────────────────────────────────
    std::vector<std::string> shopItems = {"Exit Shop", "Life Essence", "Hellfire Stew"};
    std::vector<int> itemPrice         = {0, 500, 1000};
    int shopChoice = -1;
    int quantity   = 0;

    player.openShop();
    player.purchaseChoice(shopChoice, quantity, shopItems, itemPrice);

    // ── First battle ──────────────────────────────────────────────────
    int userInput = 0;

    User currentEnemy = player.createEnemy(underworldRealm, humanRealm, heavenRealm,
                                           possibleEnemiesDemon, possibleEnemiesHuman,
                                           possibleEnemiesHeaven);
    currentEnemy.totalHP = currentEnemy.currentHP;

    player.startBattle(currentEnemy);
    player.battleStats(currentEnemy);
    player.battleCommands(currentEnemy, userInput);

    if (player.isDead == true)
        return 0;

    // ── Continue loop ─────────────────────────────────────────────────
    while (userInput != 2)
    {
        std::cout << "Would you like to battle another enemy?" << std::endl;
        std::cout << "[1] Yes -- Fight another enemy" << std::endl;
        std::cout << "[2] No  -- Quit"                << std::endl;
        std::cout << "> ";
        std::cin >> userInput;

        if (userInput == 1)
        {
            userInput = 0;
            CLEAR();
            player.showStats();

            User currentEnemy = player.createEnemy(underworldRealm, humanRealm, heavenRealm,
                                                   possibleEnemiesDemon, possibleEnemiesHuman,
                                                   possibleEnemiesHeaven);
            currentEnemy.totalHP = currentEnemy.currentHP;

            player.startBattle(currentEnemy);
            player.battleStats(currentEnemy);
            player.battleCommands(currentEnemy, userInput);

            if (player.isDead == true)
                return 0;
        }
    }

    std::cout << std::endl;
    std::cout << "Quitting game." << std::endl;
    return 0;
}