#include "Game.h"
#include "Tile.h"
#include "Gold.h"
#include "Character.h"
#include "Player.h"

Game::Game()
{
	InitWindow(screenWidth, screenHeight, "Plat");
	SetTargetFPS(30);
	m_Player = new Player({ 400, 100 }, 25);
	//Enemy1 = new Enemy({700, 100}, 25);
}

Game::~Game()
{
}

void Game::InitGame()
{
	for (int i = 0; i < 31; i++)
	{
		map.push_back(new Brick(i * 25, 425, 25));
		map.push_back(new Brick(i * 25, 400, 25));

		map.push_back(new Stairs(625, i * 25, 25));
		map.push_back(new Stairs(150, i * 25, 25));

		map.push_back(new Wall(775, i * 25, 25));
		map.push_back(new Wall(0, i * 25, 25));
		map.push_back(new Wall(i * 25, 575, 25));
		map.push_back(new Brick(i * 25, 550, 25));
	}

	for (int i = 0; i < 5; i++)
	{
		map.push_back(new Brick((i * 25) + 25, 300, 25));
		map.push_back(new Brick((i * 25) + 650, 300, 25));
	}

	enemy.push_back(new Enemy({ 700, 275 }, 25));
	enemy.push_back(new Enemy({ 1000, 275 }, 25));

	/*Brick* b = new Brick(300, 375, 25);
	b->SetIsActive(false);*/

	map.push_back(new InvisFlip(300, 375, 25));
	map.push_back(new InvisFlip(500, 375, 25));

	//map.push_back(b);

	ballPos = { (float)screenWidth / 2,(float)screenWidth / 2 };
}

void Game::Update()
{
	if (IsKeyPressed(KEY_SPACE) && runGame == false)
	{
		ResetGame();
		runGame = true;
	}
	if (runGame == true)
	{
		m_Player->Update();
		//Enemy1->EnemyUpdate();

		for (auto temp = coins.begin(); temp != coins.end();)
		{
			(*temp)->Draw();
			if (m_Player->CollectGold(**temp))
			{
				(*temp)->SetIsActive(false);
				delete* temp;
				temp = coins.erase(temp);
				points += 1;
				if (points >= coinCount)
					winGame = true;
			}
			else
			{
				++temp;
			}
		}

		float dt = GetFrameTime();
		m_Player->Update();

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
			m_Player->Collision(*t);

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

		m_Player->Dig(map);
		m_Player->Update();

		if (m_Player->position.y >= 600)
		{
			loseGame = true;
		}
	}

}

void Game::Draw()
{
	BeginDrawing();
	if (runGame == true && !loseGame && !winGame)
	{
		ClearBackground(BLACK);
		//DrawCircleV(ballPos, 50, RED);
		m_Player->Update();
		m_Player->Draw();
		for (auto ie : enemy)
		{
			ie->EnemyUpdate();
			if (ie->EnemyCollidesPlayer(*m_Player) && ie->trapped == false)
				HP-=20;
			if (HP <= 0)
				loseGame = true;
			ie->EnemyDraw();
		}
		//Enemy1->EnemyUpdate();
		for (auto i : map)
		{
			m_Player->Collision(*i);
			i->Draw();
			for (auto ie : enemy)
			{
				ie->EnemyCollision(*i);
			}
			//Enemy1->EnemyCollision(*i);
		}
		for (auto ie : enemy)
		{
			ie->EnemyUpdate();
			ie->EnemyDraw();
		}
		m_Player->Update();
		m_Player->Draw();

		//Enemy1->EnemyDraw();

		//DrawText("Score: ", 10, 10, 25, WHITE);
		DrawText(TextFormat("Gold: %d", points), 10, 10, 25, WHITE);
		DrawText(TextFormat("/%d", coinCount), 100, 10, 25, WHITE);
		//DrawText("HP: ", 10, 40, 25, WHITE);
		DrawText(TextFormat("HP: %d", HP), 10, 40, 25, WHITE);
	}
	else if (winGame)
	{
		runGame = false;
		ClearBackground(YELLOW);
		DrawText("YOU WON", 325, 250, 25, BLACK);
		DrawText("Press Space to Restart", 235, 350, 25, BLACK);
	}
	else if (loseGame)
	{
		runGame = false;
		ClearBackground(RED);
		DrawText("YOU DIED", 325, 250, 25, BLACK);
		DrawText("Press Space to Restart", 235, 350, 25, BLACK);
	}
	else
	{
		ClearBackground(DARKBLUE);
		DrawText("LOAD RUNNER", 325, 250, 25, YELLOW);
		DrawText("Press Space to Start",275, 350, 25, ORANGE);

		DrawText("Hold A to move left, D to move right", 25, 450, 25, BLACK);
		DrawText("Use Z and X to destroy blocks behind and in front of you ", 25, 500, 25, BLACK);
		DrawText("Hold W to go up ladders", 25, 550, 25, BLACK);
	}
	EndDrawing();
}

void Game::ResetGame()
{
	HP = 100;
	points = 0;

	winGame = false;
	loseGame = false;

	m_Player->ResetPos({ 400, 100 });
	enemy[0]->ResetPos({ 350, 100 });
	enemy[1]->ResetPos({ 650, 100 });

	coins.clear();
	
	coins.push_back(new Gold(100, 275, 25));
	coins.push_back(new Gold(50, 275, 25));
	coins.push_back(new Gold(275, 375, 25));

	//std::cout << "coins are: " << coins.size() << '\n';
	coinCount = coins.size();

}


