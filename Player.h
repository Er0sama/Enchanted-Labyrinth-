#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Maze.h"
#include "inventory.h"
#include "HP.h"

using namespace std;
using namespace sf;

class Player
{
public:
	Texture player_tex;
	Sprite player_sprite;
	int x;
	int y;
	inventory inv;
	hp health;
	hp *atk;

	Player();
	void draw(RenderWindow &window);
	void pick_item(item *Item);
	void display_inventory(Event &event, RenderWindow &window, bool &display);
	int Movement(char key, Block **Maze, vector<pair<int, int>> &shortest_path);
};