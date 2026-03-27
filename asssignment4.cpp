#include <iostream>

using std::cout; using std::cin; using std::endl;

class Enemy {
    public:
        Enemy();
        void defend(int damage);
        bool isAlive();
        int baseDamage;
        int getHealth();
    protected:
        int health;
        void updateHealth(int amount);
    private:
};

Enemy::Enemy() {
    health = 300;
    baseDamage = 40;
}

void Enemy::defend(int damage) {
    updateHealth(-damage);
}

bool Enemy::isAlive() {
    if (health > 0) {
        return true;
    }
    return false;
}

void Enemy::updateHealth(int amount) {
    health += amount;
}

int Enemy::getHealth() {
    return health;
}

/* -------------- */

class Weapon {
    public:
        Weapon();
    protected:
        int damage;
        void updateDamage(int amount);
    private:
};

Weapon::Weapon() : damage {40} {
}

void Weapon::updateDamage(int amount) {
    damage += amount;
}

/* -------------- */

class Sword : public Weapon {
    public:
        Sword();
        void attack(Enemy& enemy);
    protected:
    private:
};

Sword::Sword() {
    damage = 60;
}

void Sword::attack(Enemy& enemy) {
    enemy.defend(damage);

    if (damage > 30) {
        updateDamage(-5);
    }
}


/* -------------- */

class Dagger : public Weapon{
    public:
        Dagger();

        void attack(Enemy& enemy);
    protected:
    private:
};

Dagger::Dagger() /*: damage {30} */{    // Member Initializer List'te tanımlamak
    damage = 30;                        // için o Class'a ait olması lazım.
}

void Dagger::attack(Enemy& enemy) {
    int critChance = rand() % 2;
    if (critChance == 0) {
        enemy.defend(damage*2);
    } else {
        enemy.defend(damage);
    }
}

/* -------------- */


class Player {
    public:
        Player();
        void attack(Enemy& enemy);
        bool isAlive();
        void selectWeapon(bool selection);
        virtual void defend(int damage);
        int getHealth();
    protected:
        int health;
        void updateHealth(int amount);
    private:
        Sword sword;
        Dagger dagger;
        bool selectedWeapon;     // 0: Sword, 1: Dagger
};

Player::Player() : health {300}, selectedWeapon {0} {

}

void Player::attack(Enemy& enemy) {
    if (!selectedWeapon) {
        sword.attack(enemy);
    } else {
        dagger.attack(enemy);
    }
}

bool Player::isAlive() {
    if (health > 0) {
        return true;
    }
    return false;
}

void Player::selectWeapon(bool selection) {
    selectedWeapon = selection;
}

void Player::updateHealth(int amount) {
    health += amount;
}

void Player::defend(int damage) {
    
}

int Player::getHealth() {
    return health;
}

/* -------------- */

class ArmoredPlayer : public Player {       // .
    public:
        ArmoredPlayer();
        void defend(int damage);
    protected:
        bool isFirstDefence;
    private:
};

ArmoredPlayer::ArmoredPlayer() : isFirstDefence {true} {
}

void ArmoredPlayer::defend(int damage) {
    if (isFirstDefence) {
        cout << "First Attack Blocked." << endl;
        isFirstDefence = false;
        return;
    } else {
        updateHealth(-damage*80/100);
    }
}

/* -------------- */

class HealerPlayer : public Player {
    public:
        void defend(int damage);
    protected:
    private:
};

void HealerPlayer::defend(int damage) {
    int healChance = rand() % 20;
    if (healChance == 1) {
        cout << "Healed!" << endl;
        updateHealth(+damage);
    } else {
        updateHealth(-damage);
    }
}

/* -------------- */

class Game {
    public:
        Game();
        void selectPlayer(bool selection);
        void playTurn();
        bool gameEnded;     // 0 by default, 1: Game Ended.
        void setPlayersAndEnemies(ArmoredPlayer armoredInput, HealerPlayer healerInput, Enemy enemyInput);
        int getPlayerHealth();
        int getEnemyHealth();
    protected:
    private:
        ArmoredPlayer armoredPlayer;
        HealerPlayer healerPlayer;
        bool selectedPlayer;    // 0: Armored, 1:Healer
        Enemy enemy;
};

Game::Game() {
    gameEnded = false;
}

void Game::selectPlayer(bool selection) {
    selectedPlayer = selection;
}

void Game::playTurn() {
    Player* thePlayer;
    if (!selectedPlayer) {
        thePlayer = &armoredPlayer;
    } else {
        thePlayer = &healerPlayer;
    }

    thePlayer->attack(enemy);

    if (!enemy.isAlive()) {
        gameEnded = true;
        return;
    } else {
        thePlayer->defend(enemy.baseDamage);
    }

    if (!thePlayer->isAlive()) {
        gameEnded = true;
        return;
    }
}

void Game::setPlayersAndEnemies(ArmoredPlayer armoredInput, HealerPlayer healerInput, Enemy enemyInput) {
    armoredPlayer = armoredInput;
    healerPlayer = healerInput;
    enemy = enemyInput;
}

int Game::getPlayerHealth() {
    return ((selectedPlayer ? healerPlayer.getHealth() : armoredPlayer.getHealth()));
}

int Game::getEnemyHealth() {
    return enemy.getHealth();
}

int main() {
    srand(time(0));

    bool selectedWeapon;
    cout << "Select weapon (0 for Sword, 1 for Dagger): ";
    cin >> selectedWeapon;

    ArmoredPlayer armoredObj; HealerPlayer healerObj; Enemy enemyObj;
    armoredObj.selectWeapon(selectedWeapon);
    healerObj.selectWeapon(selectedWeapon);

    Game gameObj;
    gameObj.setPlayersAndEnemies(armoredObj, healerObj, enemyObj);

    bool selectedPlayer;
    cout << "Select player (0 for Armored, 1 for Healer): ";
    cin >> selectedPlayer;
    gameObj.selectPlayer(selectedPlayer);

    cin.ignore();   // Önceki inputtan kalan \n'yi temizlemek için, yoksa alttaki getchar
                    // \n'yi kapıyor.

    while(true) {
        gameObj.playTurn();
        cout << "Player Health: " << gameObj.getPlayerHealth() << endl;
        cout << "Enemy Health: " << gameObj.getEnemyHealth() << endl;
        cout << "Press a key to continue" << endl;
        if (gameObj.gameEnded)
            break;
        getchar();
    }

    return 0;
}