#include "Maze.h"

void Block::draw(RenderWindow &window, int x, int y, Texture &wallTexture, Texture &pathTexture)
{
    // Draw path
    Sprite pathSprite(pathTexture);
    pathSprite.setPosition(x, y);
    window.draw(pathSprite);

    // Draw walls
    for (int i = 0; i < 4; ++i)
    {
        if (walls[i])
        {
            Sprite sprite;
            if (i == 0)
            { // Top wall
                sprite.setTexture(wallTexture);
                sprite.setPosition(x, y);
                sprite.setRotation(-90);
                window.draw(sprite);
            }
            else if (i == 1)
            { // Right wall
                sprite.setTexture(wallTexture);
                sprite.setPosition(x + CELL_SIZE, y);
                window.draw(sprite);
            }
            else if (i == 2)
            { // Bottom wall
                sprite.setTexture(wallTexture);
                sprite.setPosition(x, y + CELL_SIZE);
                sprite.setRotation(-90);
                window.draw(sprite);
            }
            else if (i == 3)
            { // Left wall
                sprite.setTexture(wallTexture);
                sprite.setPosition(x, y);
                window.draw(sprite);
            }
        }
    }
}

void shuffleArray(item **arr, int rows)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    for (int i = rows - 1; i > 0; --i)
    {
        int j = std::uniform_int_distribution<int>(0, i)(gen);
        std::swap(arr[i][0], arr[j][0]);
    }
}

void generateMaze(Block **maze, int row, int col)
{
    static std::default_random_engine generator(std::chrono::system_clock::now().time_since_epoch().count());

    maze[row][col].visited = true;

    vector<int> directions = {0, 1, 2, 3};
    shuffle(directions.begin(), directions.end(), generator);

    for (int dir : directions)
    {
        int newRow = row, newCol = col;
        if (dir == 0)
            newRow--;
        else if (dir == 1)
            newCol++;
        else if (dir == 2)
            newRow++;
        else if (dir == 3)
            newCol--;

        if (newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS && !maze[newRow][newCol].visited)
        {
            // Mark the wall between the current cell and the next cell as open
            if (dir == 0)
            {
                maze[row][col].walls[0] = false;
                maze[newRow][col].walls[2] = false;
            }
            else if (dir == 1)
            {
                maze[row][col].walls[1] = false;
                maze[row][newCol].walls[3] = false;
            }
            else if (dir == 2)
            {
                maze[row][col].walls[2] = false;
                maze[newRow][col].walls[0] = false;
            }
            else if (dir == 3)
            {
                maze[row][col].walls[3] = false;
                maze[row][newCol].walls[1] = false;
            }

            generateMaze(maze, newRow, newCol);
        }
    }
}

int **MazeToAdjacencyMatrix(Block **maze, int rows, int cols)
{
    // Initialize adjacency matrix with 0 (unreachable) for all cells
    int **adj_maze = new int *[rows * cols];
    for (int i = 0; i < rows * cols; ++i)
    {
        adj_maze[i] = new int[rows * cols];
        for (int j = 0; j < rows * cols; ++j)
        {
            adj_maze[i][j] = 0;
        }
    }
    // Iterate over each cell in the maze
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            if (!maze[i][j].walls[0])
            {
                // Check upper neighbor
                if (i > 0 && !maze[i - 1][j].walls[2])
                {
                    int u = i * cols + j;
                    int v = (i - 1) * cols + j;
                    adj_maze[u][v] = 1;
                    adj_maze[v][u] = 1;
                }
            }
            if (!maze[i][j].walls[1])
            {
                // Check right neighbor
                if (j < cols - 1 && !maze[i][j + 1].walls[3])
                {
                    int u = i * cols + j;
                    int v = i * cols + (j + 1);
                    adj_maze[u][v] = 1;
                    adj_maze[v][u] = 1;
                }
            }
            if (!maze[i][j].walls[2])
            {
                // Check lower neighbor
                if (i > 0 && !maze[i + 1][j].walls[0])
                {
                    int u = i * cols + j;
                    int v = (i + 1) * cols + j;
                    adj_maze[u][v] = 1;
                    adj_maze[v][u] = 1;
                }
            }
            if (!maze[i][j].walls[3])
            {
                // Check left neighbor
                if (j < cols - 1 && !maze[i][j - 1].walls[1])
                {
                    int u = i * cols + j;
                    int v = i * cols + (j - 1);
                    adj_maze[u][v] = 1;
                    adj_maze[v][u] = 1;
                }
            }
        }
    }
    return adj_maze;
}

void display_matrix(int **maze)
{
    for (int i = 0; i < ROWS * COLS; i++)
    {
        for (int j = 0; j < ROWS * COLS; j++)
        {
            cout << maze[i][j];
        }
        cout << endl;
    }
    cout << endl;
}

vector<pair<int, int>> bfsShortestPath(int **adjacencyMatrix, int startRow, int startCol, int endRow, int endCol)
{
    bool visited[ROWS * COLS] = {false};
    int parent[ROWS * COLS] = {-1};
    queue<int> q;

    int startIndex = startRow * COLS + startCol;
    int endIndex = endRow * COLS + endCol;

    visited[startIndex] = true;
    q.push(startIndex);

    while (!q.empty())
    {
        int head = q.front();
        q.pop();

        if (head == endIndex)
            break;

        for (int neighbor = 0; neighbor < ROWS * COLS; ++neighbor)
        {
            if (!visited[neighbor] && adjacencyMatrix[head][neighbor])
            {
                visited[neighbor] = true;
                q.push(neighbor);
                parent[neighbor] = head;
            }
        }
    }

    vector<pair<int, int>> shortestPath;
    int curr = endIndex;

    while (curr != -1)
    {
        int row = curr / COLS;
        int col = curr % COLS;
        shortestPath.push_back({row, col});
        curr = parent[curr];
    }

    reverse(shortestPath.begin(), shortestPath.end());
    return shortestPath;
}

void printShortestPath(const vector<pair<int, int>> &path)
{
    cout << "Shortest Path:" << endl;
    for (const auto &cell : path)
    {
        cout << "(" << cell.first << ", " << cell.second << ") ";
    }
    cout << endl;
}

void mark_path(vector<pair<int, int>> &shortest_path, Block **maze)
{
    for (int i = 0; i < shortest_path.size(); i++)
        maze[shortest_path[i].first][shortest_path[i].second].path = true;
}

void draw_path(RenderWindow &window, Block **maze, vector<pair<int, int>> &shortest_path)
{
    Texture guideTexture;
    int x = 0;
    int y = 0;
    for (int i = 0; i < shortest_path.size(); i++)
    {
        if (x < shortest_path[i].first)
        {
            if (!guideTexture.loadFromFile("resources/down.png"))
            {
                cerr << "Failed to load guide texture." << endl;
            }
        }
        else if (x > shortest_path[i].first)
        {
            if (!guideTexture.loadFromFile("resources/up.png"))
            {
                cerr << "Failed to load guide texture." << endl;
            }
        }
        if (y < shortest_path[i].second)
        {
            if (!guideTexture.loadFromFile("resources/right.png"))
            {
                cerr << "Failed to load guide texture." << endl;
            }
        }
        else if (y < shortest_path[i].second)
        {
            if (!guideTexture.loadFromFile("resources/left.png"))
            {
                cerr << "Failed to load guide texture." << endl;
            }
        }

        if (maze[shortest_path[i].first][shortest_path[i].second].path)
        {
            Sprite guide(guideTexture);
            guide.setScale(0.6, 0.6);
            guide.setPosition(shortest_path[i].second * CELL_SIZE + 10, shortest_path[i].first * CELL_SIZE);
            window.draw(guide);
        }
        x = shortest_path[i].first;
        y = shortest_path[i].second;
    }
}

bool atLeastThreeTrue(bool arr[], int size)
{
    int trueCount = 0;
    for (int i = 0; i < size; ++i)
    {
        if (arr[i])
        {
            trueCount++;
            if (trueCount >= 3)
            {
                return true;
            }
        }
    }
    return false;
}

void add_items(Block **maze, AVLTree<item> &avlTree, vector<item *> List)
{
    srand(time(0));
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < 11; j++)
        {
            if (rand() % 20 == 0 && i != 0)
            {
                if (rand() % 2)
                {
                    if (!maze[i][j].enemy)
                        if (!List.empty())
                        {
                            maze[i][j].item = true;
                            int randomIndex = rand() % List.size();
                            List[randomIndex]->x = j * 32 + 8;
                            List[randomIndex]->y = i * 32;
                            avlTree.insert(List[randomIndex]);
                            List.erase(List.begin() + randomIndex);
                        }
                    if (List.empty())
                        break;
                }
                else
                {
                    if (!maze[i][j].enemy)
                        if (maze[i][j].path)
                            if (!List.empty())
                            {
                                maze[i][j].item = true;
                                int randomIndex = rand() % List.size();
                                List[randomIndex]->x = j * 32 + 8;
                                List[randomIndex]->y = i * 32;
                                avlTree.insert(List[randomIndex]);
                                List.erase(List.begin() + randomIndex);
                            }
                    if (List.empty())
                        break;
                }
            }
        }
        if (List.empty())
            break;
    }
}

void add_Enemies(Block **maze, AVLTree<Enemy> &avlTree, vector<Enemy *> List)
{
    srand(time(0));
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (rand() % 30 == 0 && i != 0)
            {
                if (rand() % 2 == 0)
                {
                    if (!maze[i][j].item)
                        if (!List.empty())
                        {
                            maze[i][j].enemy = true;
                            int randomIndex = rand() % List.size();
                            List[randomIndex]->x = j * 32 + 8;
                            List[randomIndex]->y = i * 32;
                            avlTree.insert(List[randomIndex]);
                            List.erase(List.begin() + randomIndex);
                        }
                    if (List.empty())
                        break;
                }
                else if (maze[i][j].path)
                {
                    if (!maze[i][j].item)
                        if (!List.empty())
                        {
                            maze[i][j].enemy = true;
                            int randomIndex = rand() % List.size();
                            List[randomIndex]->x = j * 32 + 8;
                            List[randomIndex]->y = i * 32;
                            avlTree.insert(List[randomIndex]);
                            List.erase(List.begin() + randomIndex);
                        }
                    if (List.empty())
                        break;
                }
            }
        }
        if (List.empty())
            break;
    }
}
