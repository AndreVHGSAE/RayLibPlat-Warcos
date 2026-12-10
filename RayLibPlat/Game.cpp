#include <iostream>
#include "Game.h"
#include "Tile.h"
#include "Player.h"

Game::Game()
{
	InitWindow(screenWidth, screenHeight, "Plat");
    SetTargetFPS(30);

}

Game::~Game()
{
}

void Game::InitGame()
{
    player = new Player(50, 25, 25);

    for (int i = 0; i < 13; i++)
    {
        map.push_back(new Brick(425, i * 25, 25));
        map.push_back(new Brick(450, i * 25, 25));
        map.push_back(new Stairs(400, i * 25, 25));
    }

    for (int i = 0; i < 19; i++)
    {
        map.push_back(new Brick(i * 25, 325, 25));
        map.push_back(new Wall(i * 25, 350, 25));
    }

    for (int i = 7; i <= 10; i++)
    {
        map.push_back(new Stairs(350, i * 25, 25));
    }
    for (int i = 7; i <= 9; i++)
    {
        map.push_back(new Stairs(100, i * 25, 25));
    }

    for (int i = 2; i <= 11; i++)
    {
        if (i != 6)
        {
            map.push_back(new Brick(375, i * 25, 25));
        }
    }

    for (int i = 10; i <= 13; i++)
    {
        map.push_back(new Brick(i * 25, 50, 25));
        map.push_back(new Brick(i * 25, 75, 25));
        map.push_back(new Brick(i * 25, 100, 25));
    }

    for (int i = 4; i <= 8; i++)
    {
        map.push_back(new Brick(i * 25, 50, 25));
    }
    for (int i = 0; i <= 8; i++)
    {
        map.push_back(new Brick(i * 25, 75, 25));
    }
    for (int i = 0; i <= 4; i++)
    {
        map.push_back(new Brick(i * 25, 100, 25));
    }
    map.push_back(new Brick(200, 100, 25));

    for (int i = 0; i <= 14; i++)
    {
        map.push_back(new Brick(i * 25, 125, 25));
    }

    for (int i = 0; i <= 3; i++)
    {
        map.push_back(new Brick(i * 25, 175, 25));
    }
    for (int i = 5; i <= 13; i++)
    {
        map.push_back(new Brick(i * 25, 175, 25));
        map.push_back(new Brick(i * 25, 200, 25));
    }

    for (int i = 8; i <= 9; i++)
    {
        map.push_back(new Brick(i * 25, 225, 25));
    }

    for (int i = 0; i <= 7; i++)
    {
        map.push_back(new Brick(i * 25, 250, 25));
    }
    map.push_back(new Brick(225, 250, 25));

    for (int i = 0; i <= 14; i++)
    {
        if (i != 8)
        {
            map.push_back(new Brick(i * 25, 275, 25));
        }
    }
    coins.push_back(new Gold(120, 130, 25));
}

void Game::Update()
{
    float dt = GetFrameTime();
    player->Update();

    for (Tile* t : map)
    {
        bool wasOpen = false;
        Brick* b = nullptr;
        if (t->GetType() == TileType::Brick)
        {
            b = static_cast<Brick*>(t);
            wasOpen = b->IsOpen();
        }

        t->Update(dt);
        player->CollisionCheck(*t);

        //if (b != nullptr) //Añadir cosas de enemigos (Andre) aqui.
        //{
        //    for (Enemy* e : enemies)
        //    {
        //        if (b->IsOpen() && CheckCollisionPointRec(e->GetCenter(), b->GetBoxCollider()))
        //        {
        //            e->SetTrapped(true);
        //        }
        //        if (wasOpen && !b->IsOpen() && CheckCollisionPointRec(e->GetCenter(), b->GetBoxCollider()))
        //        {
        //            e->Respawn();
        //        }
        //    }
        //}
    }

    player->Dig(map);
    player->Update();
    if (IsKeyDown(KEY_RIGHT)) ballPos.x += 2;
    if (IsKeyDown(KEY_LEFT)) ballPos.x -= 2;
    if (IsKeyDown(KEY_UP)) ballPos.y -= 2;
    if (IsKeyDown(KEY_DOWN)) ballPos.y += 2;
    if (IsKeyDown(KEY_Z)) Brick;
}


void Game::Draw()
{
    BeginDrawing();
    ClearBackground(DARKBLUE);
    player->Draw();
    for (auto i : map)
    {
        i->Draw();
    }
    for(auto i : coins)
        {
        i->Draw();
        }
    EndDrawing();
}