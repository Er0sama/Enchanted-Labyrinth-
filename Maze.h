#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <algorithm>
#include <random>
#include <queue>
#include "AVL.h"
#include "item.h"
#include "Enemy.h"

using namespace std;
using namespace sf;

const int WIDTH = 810;
const int HEIGHT = 610;
const int CELL_SIZE = 32;
const int ROWS = HEIGHT / CELL_SIZE;
const int COLS = WIDTH / CELL_SIZE;

class Block
{
public:
	bool visited = false;
	bool path = false;
	bool walls[4] = {true, true, true, true};
	bool item = false;
	bool enemy = false;
	void draw(RenderWindow &window, int x, int y, Texture &wallTexture, Texture &pathTexture);
};

// Function declarations
void shuffleArray(item **arr, int rows);
void generateMaze(Block **maze, int row, int col);
int **MazeToAdjacencyMatrix(Block **maze, int rows, int cols);
void display_matrix(int **maze);
vector<pair<int, int>> bfsShortestPath(int **adjacencyMatrix, int startRow, int startCol, int endRow, int endCol);
void printShortestPath(const vector<pair<int, int>> &path);
void mark_path(vector<pair<int, int>> &shortest_path, Block **maze);
void draw_path(RenderWindow &window, Block **maze, vector<pair<int, int>> &shortest_path);
bool atLeastThreeTrue(bool arr[], int size);
void add_items(Block **maze, AVLTree<item> &avlTree, vector<item *> List);
void add_Enemies(Block **maze, AVLTree<Enemy> &avlTree, vector<Enemy *> List);
