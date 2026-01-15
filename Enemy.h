#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace std;
using namespace sf;

class Enemy
{
public:
	int id = 0;
	Texture obj_tex;
	Sprite obj_sprite;
	int x = 0;
	int y = 0;
	int hp = 80;

	Enemy();
	virtual void draw(RenderWindow &window);
	virtual void shadow_atk();
	virtual void zog_atk();
	virtual void reaper_atk();
	virtual void cyclops_atk();
	virtual void iron_atk();
};

class shadow : public Enemy
{
public:
	shadow();
	void draw(RenderWindow &window) override;
};

class zonguldrok : public Enemy
{
public:
	zonguldrok();
	void draw(RenderWindow &window) override;
};

class reaper : public Enemy
{
public:
	reaper();
	void draw(RenderWindow &window) override;
};

class cyclops : public Enemy
{
public:
	cyclops();
	void draw(RenderWindow &window) override;
};

class iron_golem : public Enemy
{
public:
	iron_golem();
	void draw(RenderWindow &window) override;
};