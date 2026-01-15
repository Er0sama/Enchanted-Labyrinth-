#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string.h>

using namespace std;
using namespace sf;

class hp
{
public:
Texture ones_tex;
Sprite ones_sprite;
Texture tens_tex;
Sprite tens_sprite;
Texture hundreds_tex;
Sprite hundreds_sprite;
int x1, y1, x2, y2, x3, y3;
int value;

hp();
hp(int z);
void sprite_update();
void add_value(int x);
void draw(RenderWindow& window);
};
