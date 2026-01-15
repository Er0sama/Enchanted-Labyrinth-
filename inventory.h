#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "item.h"
#include "AVL.h"
#include "HP.h"

using namespace std;
using namespace sf;

class inventory
{
public:
Texture inv_tex;
Sprite inv_sprite;
AVLTree<item> avl_inventory;
int x;
int y;
int num_items;
vector<pair<int, int>> coordinates;

inventory();
void insert_item(item* Item);
void display(Event& event, RenderWindow& window, bool& display, hp& health, hp* atk);
void display_coor();
};
