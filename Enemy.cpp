#include "Enemy.h"

// Enemy base class implementation
Enemy::Enemy() {}

void Enemy::draw(RenderWindow &window)
{
    cout << "not working!" << endl;
}

void Enemy::shadow_atk() {}
void Enemy::zog_atk() {}
void Enemy::reaper_atk() {}
void Enemy::cyclops_atk() {}
void Enemy::iron_atk() {}

// shadow implementation
shadow::shadow()
{
    if (!obj_tex.loadFromFile("resources/shadow.png"))
    {
        cerr << "Failed to load shadow texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void shadow::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

// zonguldrok implementation
zonguldrok::zonguldrok()
{
    if (!obj_tex.loadFromFile("resources/zonguldrok.png"))
    {
        cerr << "Failed to load zonguldrok texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void zonguldrok::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

// reaper implementation
reaper::reaper()
{
    if (!obj_tex.loadFromFile("resources/reaper.png"))
    {
        cerr << "Failed to load reaper texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void reaper::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

// cyclops implementation
cyclops::cyclops()
{
    if (!obj_tex.loadFromFile("resources/cyclops.png"))
    {
        cerr << "Failed to load cyclops texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void cyclops::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

// iron_golem implementation
iron_golem::iron_golem()
{
    if (!obj_tex.loadFromFile("resources/iron.png"))
    {
        cerr << "Failed to load iron golem texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void iron_golem::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}
