#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <ctime>
#include "Maze.h"
#include "item.h"
#include "Player.h"
#include "Enemy.h"

using namespace std;
using namespace sf;

int main()
{

	AVLTree<item> avlTree_item;
	AVLTree<Enemy> avlTree_enemy;
	vector<item *> List;
	vector<Enemy *> E_list;
	Player player;
	int choice = 0;
	bool display_inv = false;

	healthpotion hp_potion;
	healthpotion hp_potion2;
	powerpotion p_potion;
	powerpotion p_potion2;
	legend_sword leg_sword;
	legend_sword leg_sword2;
	firespell f_spell;
	poisonspell p_spell;
	firespell f_spell2;
	poisonspell p_spell2;
	Armor chest;

	List.push_back(&p_potion);
	List.push_back(&hp_potion);
	List.push_back(&leg_sword);
	List.push_back(&p_potion2);
	List.push_back(&f_spell);
	List.push_back(&leg_sword2);
	List.push_back(&p_spell);
	List.push_back(&hp_potion2);
	List.push_back(&f_spell2);
	List.push_back(&p_spell2);
	List.push_back(&chest);

	for (int i = 0; i < List.size(); i++)
	{
		List[i]->id = i + 1;
	}

	iron_golem golem;
	reaper Reaper;
	zonguldrok wraith;
	shadow Soul;
	cyclops Giant;

	E_list.push_back(&golem);
	E_list.push_back(&Reaper);
	E_list.push_back(&Soul);
	E_list.push_back(&Giant);
	E_list.push_back(&wraith);

	for (int i = 0; i < E_list.size(); i++)
	{
		E_list[i]->id = i + 1;
	}

	RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Enchanted Labyrinth");

	Texture wallTexture;
	if (!wallTexture.loadFromFile("resources/wall.png"))
	{
		cerr << "Failed to load wall texture." << endl;
		return 1;
	}
	Texture pathTexture;
	if (!pathTexture.loadFromFile("resources/path.png"))
	{
		cerr << "Failed to load wall texture." << endl;
		return 1;
	}

	Clock clock_click;
	float time_click = 0;

	// Dynamically allocate 2D array for maze
	Block **maze = new Block *[ROWS];
	for (int i = 0; i < ROWS; ++i)
	{
		maze[i] = new Block[COLS];
	}

	generateMaze(maze, 0, 0);
	int **adj_maze = MazeToAdjacencyMatrix(maze, ROWS, COLS);
	int startRow = 0, startCol = 0;
	int endRow = ROWS - 1, endCol = COLS - 1;
	vector<pair<int, int>> shortestPath = bfsShortestPath(adj_maze, startRow, startCol, endRow, endCol);
	mark_path(shortestPath, maze);
	add_items(maze, avlTree_item, List);
	add_Enemies(maze, avlTree_enemy, E_list);

	while (window.isOpen())
	{
		time_click = clock_click.getElapsedTime().asSeconds();

		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();
		}
		// cout << "running!" << endl;
		if (Keyboard::isKeyPressed(Keyboard::Left)) // If left key is pressed
		{
			if (time_click > 0.25)
			{
				clock_click.restart();
				time_click = 0;
				choice = player.Movement('l', maze, shortestPath);
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Right)) // If right key is pressed
		{
			if (time_click > 0.2)
			{
				clock_click.restart();
				time_click = 0;
				choice = player.Movement('r', maze, shortestPath);
			}
		} // player will move to right
		if (Keyboard::isKeyPressed(Keyboard::Up)) // If up key is pressed
		{
			if (time_click > 0.2)
			{
				clock_click.restart();
				time_click = 0;
				choice = player.Movement('u', maze, shortestPath);
			}
		} // playet will move upwards
		if (Keyboard::isKeyPressed(Keyboard::Down)) // If down key is pressed
		{
			if (time_click > 0.2)
			{
				clock_click.restart();
				time_click = 0;
				choice = player.Movement('d', maze, shortestPath);
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::I))
		{
			if (time_click > 0.2)
			{
				display_inv = true;
				player.display_inventory(event, window, display_inv);
				clock_click.restart();
				time_click = 0;
			}
		}

		if (choice == 1)
		{
			choice = 0;
			item *temp = avlTree_item.search(player.x, player.y);
			avlTree_item.deleteNode(temp);
			player.pick_item(temp);
		}

		if (choice == 2)
		{
			choice = 0;
			Enemy *temp = avlTree_enemy.search(player.x, player.y);
			int enemy_hp = temp->hp;
			enemy_hp -= player.atk->value;

			if (player.atk->value == 100)
				player.atk->add_value(-70);

			avlTree_enemy.deleteNode(temp);
			if (enemy_hp >= 0)
				player.health.add_value(-enemy_hp);
		}

		window.clear(Color::Black);

		for (int i = 0; i < ROWS; ++i)
		{
			for (int j = 0; j < COLS; ++j)
			{
				maze[i][j].draw(window, j * CELL_SIZE, i * CELL_SIZE, wallTexture, pathTexture);
			}
		}

		draw_path(window, maze, shortestPath);
		avlTree_item.draw_items(window);
		avlTree_enemy.draw_items(window);
		player.draw(window);
		window.display();

		if (player.health.value == 0)
		{
			window.close();
		}
	}

	for (int i = 0; i < ROWS * COLS; i++)
		delete[] adj_maze[i];
	delete[] adj_maze;

	// Deallocate memory for maze
	for (int i = 0; i < ROWS; ++i)
	{
		delete[] maze[i];
	}
	delete[] maze;

	return 0;
}
