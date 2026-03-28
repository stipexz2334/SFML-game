#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <string>
#include <cmath>
#include <vector>
#include <random>
namespace Keys = sf::Keyboard;

class Player 
{
    private:
        int slashTime = 0;
        int slashCooldownTime = 0;
        bool slashCooldown = false;

        int knockbackTime = 0;
        int knockbackCooldownTime = 0;
        bool knockbackCooldown = false;
        bool knockbackRunning = false;

        float knockx = 0;
        float knocky = 0;
        float knockForce = 0;

    protected:
        sf::Texture txt;
        sf::Texture slashTxt;

        sf::Sprite *sprite;
        sf::Sprite *slashSprite;
        
        int dashTime = 0;
        int dashCooldownTime = 0;
        bool dashCooldown = false;
        bool dashRunning = false;
        float slashScale = 0.2f;
        int cooldownWantedOnSlash = 60;
    public:
        int health = 100;
        int max_health = 100;
        int damage = 10;
        int rotation = 0;
        int crotation = 0;
        int speed = 1;
        float knockbackForce = 4.0;
        float axis_x = 0; 
        float axis_y = 0;
        bool gettingHit = false;
        bool slashRunning = false;
        sf::Vector2f prevpos;
        enum EntityType
        {
            THE_PLAYER,
            THE_ENEMY,
            THE_BOSS
        };
        enum EntityType selfType = THE_PLAYER;

        //Konstruktor
        Player(const std::string& txtFile)  
        {          
            if(!txt.loadFromFile(txtFile))
            {
                std::cout<<"Nie wczytano tekstury\n";
            }
            sprite = new sf::Sprite(txt);
            sprite->setScale({0.4f,0.4f});
            if(!slashTxt.loadFromFile("slash.png"))
            {
                std::cout<<"Nie wczytano tekstury slasha\n";
            }
            slashSprite = new sf::Sprite(slashTxt);
            slashSprite->setScale({slashScale,slashScale});
        }

        //Destruktor
        ~Player()
        {
            delete sprite;
            delete slashSprite;
        }

        virtual void tracker(float x, float y) {}
        virtual void bossBar(sf::RenderWindow& window) {}
        virtual void dash() {}

        bool isHavingKnockback()
        {
            return knockbackRunning;
        }

        void wasd(sf::RenderWindow& window)
        {   
            prevpos = sprite->getPosition();
            float speedc = speed;

            if(Keys::isKeyPressed(Keys::Key::Space) || dashCooldown || dashRunning)
            {
                cooldowns(15, 120 ,dashTime, dashCooldownTime, dashCooldown, dashRunning);
                if (dashRunning)
                {
                    speedc*=10;
                }
            }
            if(Keys::isKeyPressed(Keys::Key::W))
            {
                sprite->move({0.f, -speedc});
                rotation = 270;
                axis_x = 0;
                axis_y = -1.0;
            }
            if(Keys::isKeyPressed(Keys::Key::S))
            {
                sprite->move({0.f, speedc});
                rotation = 90;
                axis_x = 0;
                axis_y = 1.0;
            }
            if(Keys::isKeyPressed(Keys::Key::A))
            {
                sprite->move({-speedc, 0.f});
                rotation = 180;
                axis_y = 0;
                axis_x = -1.0;
            }
            if(Keys::isKeyPressed(Keys::Key::D))
            {
                sprite->move({speedc, 0.f});
                rotation = 0;
                axis_y = 0;
                axis_x = 1.0;
            }
            if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)|| slashCooldown||slashRunning)
            {  
                cooldowns(20, cooldownWantedOnSlash, slashTime, slashCooldownTime, slashCooldown, slashRunning);
                if (slashRunning)
                {   
                    if (slashTime==1)
                    {
                        crotation = rotation;
                    }
                    window.draw(slash());
                }
            }

        }
        void cooldowns(int duration, int cooldown, int& currentDuration, int& cooldownDuration, bool& isOnCooldown, bool& active)
        {
            if (!(isOnCooldown) && currentDuration<=duration && !(cooldownDuration))
            {
                currentDuration++;
                active = true;
            } 
            else if(isOnCooldown && !(cooldownDuration))
            {
                isOnCooldown = false;
            } 
            else if (currentDuration>duration)
            {
                cooldownDuration = cooldown;
                currentDuration = 0;
                isOnCooldown = true;
                active = false;
            } 
            else 
            {
                cooldownDuration--;
            }
        }

        void knockback()
        {   
            cooldowns(30,0,knockbackTime,knockbackCooldownTime,knockbackCooldown,knockbackRunning);
            if(knockbackRunning)
            { 
                sprite->move({knockx*knockForce, knocky*knockForce});
            }
        }

        void setKnockbackDirection(float &force,float &e_axis_x, float &e_axis_y)
        {
            knockx = e_axis_x;
            knocky = e_axis_y;
            knockForce = force;
        }

        bool isAttacking()
        {
            return slashRunning;
        }


        sf::Sprite& getSprite()
        {
            return *sprite;
        }

        sf::Sprite &slash()
        {
            auto position = sprite->getPosition();
            slashSprite->setRotation(sf::degrees(crotation));
            if(crotation==270)
            {
                slashSprite->setPosition({position.x-25, position.y});
            } 
            else if (crotation==90)
            {
                slashSprite->setPosition({position.x+50, position.y+50});/*+50*/
            } 
            else if (crotation == 180){
                slashSprite->setPosition({position.x, position.y+50});
            } 
            else if(!(crotation)) {
                slashSprite->setPosition({position.x+50, position.y-25});
            }
            return *slashSprite;
        }
};

class Enemy: public Player
{   
    public:
        float speedc = 0.8;
        Enemy(const std::string& txtFile): Player(txtFile)
        {
            slashRunning=true;
            health = 20;
            selfType = THE_ENEMY;
            knockbackForce = 8.0;
            getSprite().setScale({0.2f,0.2f});
        }
        void tracker(float x, float y) override
        {   
            prevpos = sprite->getPosition();
            float dx = x-sprite->getPosition().x;
            float dy = y-sprite->getPosition().y;
            float direction = std::sqrt(dx*dx + dy*dy);
            if(direction)
            {
                axis_x = dx/direction;
                axis_y = dy/direction;
            }
            sprite->move({axis_x*speedc,axis_y*speedc});
        }
};

class Boss: public Player
{   
    private:
        int attackTime = 0;
        int attackCooldownTime = 0;
        bool attackCooldown = false;
        bool attackRunning = false;
        float regularSpeed = 0.8;
        float currentSpeed = 0.8;
        sf::Vector2f scale = {0.4,0.4f};
    public:
        Boss(const std::string& txt): Player(txt)
        {
            health = 150;
            max_health = health;
            slashRunning=true;
            selfType = THE_BOSS;
            slashScale = 0.1f;
            getSprite().setScale(scale);
        }
        void tracker(float x, float y) override
        {   
            prevpos = sprite->getPosition();
            float dx = x-sprite->getPosition().x;
            float dy = y-sprite->getPosition().y;
            float direction = std::sqrt(dx*dx + dy*dy);
            if(direction)
            {
                axis_x = dx/direction;
                axis_y = dy/direction;
            }
            dash();
            sprite->move({axis_x*currentSpeed,axis_y*currentSpeed});
        }
        void dash() override
        {   
            cooldowns(15, 500 ,dashTime, dashCooldownTime, dashCooldown, dashRunning);
            if (dashRunning)
            {
                currentSpeed=5;
            } 
            else
            {
                currentSpeed = regularSpeed;
            }
        }
        void bossBar(sf::RenderWindow& window) override
        {
            sf::Font um("um.ttf");
            sf::Text hp(um);
            auto curHp = std::to_string(health);
            hp.setString("Zdrowie: "+curHp+"/"+std::to_string(max_health));
            hp.setPosition({960,0});
            window.draw(hp);
        }
};


void hitbox(Player& self, sf::Sprite& hitter, Player& opponent, sf::Sprite& hitted)
{
    auto hittedHitbox = hitted.getGlobalBounds();
    auto hitterHitbox = hitter.getGlobalBounds();
    auto result1 = hittedHitbox.findIntersection(hitterHitbox).has_value();
    if (!(opponent.gettingHit) && result1 && self.slashRunning)
    {   
        if (opponent.selfType==2)
        {   
        std::cout<<"detect\n";
        }
        opponent.knockback();
        opponent.health-=self.damage;
        opponent.gettingHit = true;
        std::cout<<opponent.selfType<<"\n"<<"Zdrowie:"<<opponent.health<<"\n";
        opponent.setKnockbackDirection(self.knockbackForce, self.axis_x, self.axis_y);
        opponent.knockback();
    } 
    else if (!(result1)) 
    {
        opponent.gettingHit = false;
    }
    if(self.isHavingKnockback())
    {
        self.knockback();
    }
}
int randomizer(int min, int max)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(min,max);
    return dist(gen);
}
float randomizerFloat(float min, float max)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(min,max);
    return dist(gen);
}
void upgrade(Player& player)
{
    auto upgraded = randomizer(1,3);
    switch (upgraded)
    {
    case 1:
        player.max_health+=20;
        player.health+=20;
        break;
    case 2:
        player.damage+=5;
        break;
    case 3:
        player.speed+=0.2;
        break;
    }
}
sf::Vector2f randPos()
{
    sf::Vector2f vec = {randomizerFloat(0,600),randomizerFloat(0,600)};
    return vec;
}
bool arena(sf::RenderWindow &window, sf::RectangleShape borders, sf::Sprite object)
{
    auto box = borders.getGlobalBounds();
    auto interferer = object.getGlobalBounds();
    auto result2 = interferer.findIntersection(box);
    if (result2)
    {
        return true;
    }
    return false;
}
std::vector<std::unique_ptr<Player>> generate(int amount, const std::string& txt)
{   
    std::vector<std::unique_ptr<Player>> vector;
    vector.reserve(amount);
    for(int i=0;i<amount;i++)
    {
        vector.push_back(std::make_unique<Enemy>(txt));
    }
    for (auto& bum: vector)
    {   
        bum->getSprite().setPosition(randPos());
        bum->getSprite().setScale({0.2f,0.2f});
    }
    return vector;
}
void enemyListControl(std::vector<std::unique_ptr<Player>>& enemy_list, sf::RenderWindow& window, sf::RectangleShape& borders,sf::Vector2f playerPosition)
{
    for (int i=0;i<enemy_list.size();i++)
    {   
        if(enemy_list.at(i)->health<=0)
        {   
            std::cout<<"Działa1\n";
            enemy_list.erase(enemy_list.begin()+i);
            std::cout<<"Działa2\n";
        }
        else
        {
            window.draw(enemy_list.at(i)->getSprite());
            if (arena(window, borders, enemy_list.at(i)->getSprite()))
            {
                enemy_list.at(i)->tracker(playerPosition.x,playerPosition.y);
            } 
            else 
            {
                enemy_list.at(i)->getSprite().setPosition(enemy_list.at(i)->prevpos);
            }
        }
    }
}