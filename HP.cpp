#include "HP.h"

hp::hp()
{
    value = 100;
    ones_tex.loadFromFile("resources/number_0.png");
    ones_sprite.setTexture(ones_tex);
    ones_sprite.setScale(1.25, 1.25);
    tens_tex.loadFromFile("resources/number_0.png");
    tens_sprite.setTexture(tens_tex);
    tens_sprite.setScale(1.25, 1.25);
    hundreds_tex.loadFromFile("resources/number_1.png");
    hundreds_sprite.setTexture(hundreds_tex);
    hundreds_sprite.setScale(1.25, 1.25);
    y1 = 165;
    y2 = 165;
    y3 = 165;
    x1 = 400;
    x2 = x1 + 20;
    x3 = x2 + 20;
    hundreds_sprite.setPosition(x1, y1);
    tens_sprite.setPosition(x2, y2);
    ones_sprite.setPosition(x3, y3);
}

hp::hp(int z)
{
    value = 30;
    ones_tex.loadFromFile("resources/number_0.png");
    ones_sprite.setTexture(ones_tex);
    ones_sprite.setScale(1.25, 1.25);
    tens_tex.loadFromFile("resources/number_3.png");
    tens_sprite.setTexture(tens_tex);
    tens_sprite.setScale(1.25, 1.25);
    hundreds_tex.loadFromFile("resources/number_0.png");
    hundreds_sprite.setTexture(hundreds_tex);
    hundreds_sprite.setScale(1.25, 1.25);
    y1 = 165;
    y2 = 165;
    y3 = 165;
    x1 = z;
    x2 = x1 + 20;
    x3 = x2 + 20;
    hundreds_sprite.setPosition(x1, y1);
    tens_sprite.setPosition(x2, y2);
    ones_sprite.setPosition(x3, y3);
}

void hp::sprite_update()
{
    if (value <= 100)
    {
        int hun = value / 100;
        int ten = (value / 10) % 10;
        int one = 0;
        switch (one)
        {
        default:
            ones_tex.loadFromFile("resources/number_0.png");
            ones_sprite.setTexture(ones_tex);
            break;
        }
        switch (ten)
        {
        case 1:
            tens_tex.loadFromFile("resources/number_1.png");
            tens_sprite.setTexture(tens_tex);
            break;
        case 2:
            tens_tex.loadFromFile("resources/number_2.png");
            tens_sprite.setTexture(tens_tex);
            break;
        case 3:
            tens_tex.loadFromFile("resources/number_3.png");
            tens_sprite.setTexture(tens_tex);
            break;
        case 4:
            tens_tex.loadFromFile("resources/number_4.png");
            tens_sprite.setTexture(tens_tex);
            break;
        case 5:
            tens_tex.loadFromFile("resources/number_5.png");
            tens_sprite.setTexture(tens_tex);
            break;
        case 6:
            tens_tex.loadFromFile("resources/number_6.png");
            tens_sprite.setTexture(tens_tex);
            break;
        case 7:
            tens_tex.loadFromFile("resources/number_7.png");
            tens_sprite.setTexture(tens_tex);
            break;
        case 8:
            tens_tex.loadFromFile("resources/number_8.png");
            tens_sprite.setTexture(tens_tex);
            break;
        case 9:
            tens_tex.loadFromFile("resources/number_9.png");
            tens_sprite.setTexture(tens_tex);
            break;
        default:
            tens_tex.loadFromFile("resources/number_0.png");
            tens_sprite.setTexture(tens_tex);
            break;
        }
        switch (hun)
        {
        case 1:
            hundreds_tex.loadFromFile("resources/number_1.png");
            hundreds_sprite.setTexture(hundreds_tex);
            break;
        default:
            hundreds_tex.loadFromFile("resources/number_0.png");
            hundreds_sprite.setTexture(hundreds_tex);
            break;
        }
    }
}

void hp::add_value(int x)
{
    value += x;
    if (value > 100)
        value = 100;
    sprite_update();
}

void hp::draw(RenderWindow &window)
{
    window.draw(ones_sprite);
    window.draw(tens_sprite);
    window.draw(hundreds_sprite);
}
