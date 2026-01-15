#include "item.h"

// item base class implementation
item::item() {}

void item::draw(RenderWindow &window)
{
    cout << "not working!" << endl;
}

int item::unique_effect()
{
    return 0;
}

// healthpotion implementation
healthpotion::healthpotion()
{
    if (!obj_tex.loadFromFile("resources/healthpotion.png"))
    {
        cerr << "Failed to load healthpotion texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void healthpotion::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

int healthpotion::unique_effect()
{
    return 100;
}

// powerpotion implementation
powerpotion::powerpotion()
{
    if (!obj_tex.loadFromFile("resources/powerpotion.png"))
    {
        cerr << "Failed to load powerpotion texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void powerpotion::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

int powerpotion::unique_effect()
{
    return 30;
}

// firespell implementation
firespell::firespell()
{
    if (!obj_tex.loadFromFile("resources/fire_spell.png"))
    {
        cerr << "Failed to load fire spell texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void firespell::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

int firespell::unique_effect()
{
    return 20;
}

// poisonspell implementation
poisonspell::poisonspell()
{
    if (!obj_tex.loadFromFile("resources/poison_spell.png"))
    {
        cerr << "Failed to load poison spell texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void poisonspell::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

int poisonspell::unique_effect()
{
    return 20;
}

// legend_sword implementation
legend_sword::legend_sword()
{
    if (!obj_tex.loadFromFile("resources/leg_sword.png"))
    {
        cerr << "Failed to load legendary sword texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void legend_sword::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

int legend_sword::unique_effect()
{
    return 100;
}

// Armor implementation
Armor::Armor()
{
    if (!obj_tex.loadFromFile("resources/armor.png"))
    {
        cerr << "Failed to load armor texture." << endl;
    }
    obj_sprite.setTexture(obj_tex);
    obj_sprite.setScale(0.75, 0.75);
}

void Armor::draw(RenderWindow &window)
{
    obj_sprite.setPosition(x, y);
    window.draw(obj_sprite);
}

int Armor::unique_effect()
{
    return 50;
}
