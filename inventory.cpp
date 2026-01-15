#include "inventory.h"

inventory::inventory()
{
    if (!inv_tex.loadFromFile("resources/inv.jpg"))
    {
        cout << "Failed to load inventory texture." << endl;
    }
    inv_sprite.setTexture(inv_tex);
    x = 230;
    y = 160;
    num_items = 0;
    inv_sprite.setPosition(x, y);
}

void inventory::insert_item(item *Item)
{
    int X = 277;
    int Y = 215;

    for (int i = 0; i < num_items; i++)
    {
        X += 55;
        if (i >= 4 && Y == 215)
        {
            X = 277;
            Y += 55;
        }
        if (i >= 9 && Y == 270)
        {
            X = 277;
            Y += 55;
        }
    }

    coordinates.push_back({X, Y});
    Item->x = X;
    Item->y = Y;
    Item->obj_sprite.setScale(1.25, 1.25);
    avl_inventory.insert(Item);
    num_items++;
}

void inventory::display(Event &event, RenderWindow &window, bool &display, hp &health, hp *atk)
{
    float time_click = 0;
    Clock tick;

    while (display)
    {
        time_click = tick.getElapsedTime().asSeconds();
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }
        if (Keyboard::isKeyPressed(Keyboard::I))
        {
            if (time_click > 0.3)
            {
                tick.restart();
                time_click = 0;
                display = false;
            }
        }

        // Handle number key inputs for inventory slots
        for (int key = 0; key <= 9; key++)
        {
            if (Keyboard::isKeyPressed(static_cast<Keyboard::Key>(Keyboard::Num0 + key)))
            {
                int index = (key == 0) ? 9 : key - 1;
                if (coordinates.size() > index)
                {
                    item *temp = avl_inventory.search(coordinates[index].first, coordinates[index].second);
                    if (temp != nullptr)
                    {
                        avl_inventory.deleteNode(temp);
                        if (temp->id == 2 || temp->id == 8 || temp->id == 11)
                        {
                            int val = temp->unique_effect();
                            health.add_value(val);
                        }
                        else
                        {
                            int val = temp->unique_effect();
                            atk->add_value(val);
                        }
                    }
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::P))
        {
            if (coordinates.size() >= 11)
            {
                item *temp = avl_inventory.search(coordinates[10].first, coordinates[10].second);
                if (temp != nullptr)
                {
                    avl_inventory.deleteNode(temp);
                    if (temp->id == 2 || temp->id == 8 || temp->id == 11)
                    {
                        int val = temp->unique_effect();
                        health.add_value(val);
                    }
                    else
                    {
                        int val = temp->unique_effect();
                        atk->add_value(val);
                    }
                }
            }
        }

        window.draw(inv_sprite);
        avl_inventory.draw_items(window);
        health.draw(window);
        atk->draw(window);
        window.display();
    }
}

void inventory::display_coor()
{
    for (const auto &pair : coordinates)
    {
        std::cout << "(" << pair.first << ", " << pair.second << ")" << std::endl;
    }
}
