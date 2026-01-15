#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace std;
using namespace sf;

class item
{
public:
int id = 0;
Texture obj_tex;
Sprite obj_sprite;
int x = 0;
int y = 0;

item();
virtual void draw(RenderWindow& window);
virtual int unique_effect();
};

class healthpotion : public item
{
public:
healthpotion();
void draw(RenderWindow& window) override;
int unique_effect() override;
};

class powerpotion : public item
{
public:
powerpotion();
void draw(RenderWindow& window) override;
int unique_effect() override;
};

class firespell : public item
{
public:
firespell();
void draw(RenderWindow& window) override;
int unique_effect() override;
};

class poisonspell : public item
{
public:
poisonspell();
void draw(RenderWindow& window) override;
int unique_effect() override;
};

class legend_sword : public item
{
public:
legend_sword();
void draw(RenderWindow& window) override;
int unique_effect() override;
};

class Armor : public item
{
public:
Armor();
void draw(RenderWindow& window) override;
int unique_effect() override;
};
