#include "Player.h"

Player::Player()
{
    player_tex.loadFromFile("resources/player_right.png");
    player_sprite.setTexture(player_tex);
    x = 8;
    y = 0;
    atk = new hp(500);
}

void Player::draw(RenderWindow &window)
{
    player_sprite.setPosition(x, y);
    player_sprite.setScale(0.75, 0.75);
    window.draw(player_sprite);
}

void Player::pick_item(item *Item)
{
    inv.insert_item(Item);
}

void Player::display_inventory(Event &event, RenderWindow &window, bool &display)
{
    inv.display(event, window, display, health, atk);
}

int Player::Movement(char key, Block **Maze, vector<pair<int, int>> &shortest_path)
{
    int i = y / 32;
    int j = x / 32;
    if (key == 'u')
    {
        if (!Maze[i][j].walls[0])
        {
            y -= 32;
        }
    }
    else if (key == 'r')
    {
        player_tex.loadFromFile("resources/player_right.png");
        player_sprite.setTexture(player_tex);
        if (!Maze[i][j].walls[1])
        {
            x += 32;
        }
    }
    else if (key == 'd')
    {
        if (!Maze[i][j].walls[2])
        {
            y += 32;
        }
    }
    else if (key == 'l')
    {
        player_tex.loadFromFile("resources/player_left.png");
        player_sprite.setTexture(player_tex);
        if (!Maze[i][j].walls[3])
        {
            x -= 32;
        }
    }

    i = y / 32;
    j = x / 32;

    for (int k = 0; k < shortest_path.size(); k++)
    {
        if (i == shortest_path[k].first && j == shortest_path[k].second)
        {
            Maze[i][j].path = false;
            break;
        }
    }

    if (Maze[i][j].item)
    {
        Maze[i][j].item = false;
        return 1;
    }
    else if (Maze[i][j].enemy)
    {
        Maze[i][j].enemy = false;
        return 2;
    }
    return 0;
}
