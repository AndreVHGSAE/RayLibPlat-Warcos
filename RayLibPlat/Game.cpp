#include "Game.h"
#include "Tile.h"
#include "Gold.h"
#include "Character.h"
#include "Player.h"

Game::Game()
{
	InitWindow(screenWidth, screenHeight, "Plat");
	SetTargetFPS(30);
	m_Player = new Player({ 350, 450 }, 25);
	//Enemy1 = new Enemy({700, 100}, 25);
}

Game::~Game()
{
}

void Game::InitGame()
{
	for (int i = 0; i < 32; i++)
	{
		map.push_back(new Wall(i * 25, 0, 25));
		map.push_back(new Wall(i * 25, 25, 25));
		map.push_back(new Wall(i * 25, 575, 25));
	}

	for (int i = 2; i < 23; i++)
	{
		map.push_back(new Wall(0, i * 25, 25));
		map.push_back(new Wall(25, i * 25, 25));
		map.push_back(new Wall(750, i * 25, 25));
		map.push_back(new Wall(775, i * 25, 25));
	}

	for (int i = 2; i <= 29; i++)
	{
		map.push_back(new Brick(i * 25, 525, 25));
		map.push_back(new Brick(i * 25, 550, 25));
	}

	for (int i = 9; i <= 23; i++)
	{
		map.push_back(new Brick(i * 25, 500, 25));
	}

	for (int i = 9; i <= 20; i++)
	{
		map.push_back(new Stairs(100, i * 25, 25));
	}
	for (int i = 10; i <= 20; i++)
	{
		map.push_back(new Stairs(625, i * 25, 25));
	}

	for (int i = 2; i <= 3; i++)
	{
		map.push_back(new Brick(i * 25, 225, 25));
	}
	for (int i = 5; i <= 12; i++)
	{
		map.push_back(new Brick(i * 25, 225, 25));
	}

	for (int i = 8; i <= 14; i++)
	{
		map.push_back(new Wall(325, i * 25, 25));
	}
	for (int i = 8; i <= 12; i++)
	{
		map.push_back(new Brick(i * 25, 250, 25));
	}

	for (int i = 14; i <= 24; i++)
	{
		map.push_back(new Brick(i * 25, 250, 25));
	}
	for (int i = 15; i <= 22; i++)
	{
		map.push_back(new Brick(i * 25, 275, 25));
	}
	for (int i = 11; i <= 14; i++)
	{
		map.push_back(new Wall(575, i * 25, 25));
		map.push_back(new Wall(600, i * 25, 25));
	}

	for (int i = 26; i <= 29; i++)
	{
		map.push_back(new Brick(i * 25, 300, 25));
		map.push_back(new Brick(i * 25, 400, 25));
	}
	for (int i = 14; i <= 22; i++)
	{
		map.push_back(new Brick(i * 25, 350, 25));
	}

	enemy.push_back(new Enemy({ 175, 200 }, 25));
	enemy.push_back(new Enemy({ 250, 200 }, 25));
	enemy.push_back(new Enemy({ 450, 225 }, 25));
	enemy.push_back(new Enemy({ 425, 325 }, 25));
	enemy.push_back(new Enemy({ 500, 475 }, 25));
	enemy.push_back(new Enemy({ 125, 500 }, 25));
	enemy.push_back(new Enemy({ 675, 500 }, 25));

	/*Brick* b = new Brick(300, 375, 25);
	b->SetIsActive(false);*/

	map.push_back(new InvisFlip(125, 200, 25));
	map.push_back(new InvisFlip(275, 200, 25));
	map.push_back(new InvisFlip(375, 225, 25));
	map.push_back(new InvisFlip(600, 225, 25));
	map.push_back(new InvisFlip(375, 325, 25));
	map.push_back(new InvisFlip(525, 325, 25));
	map.push_back(new InvisFlip(225, 475, 25));
	map.push_back(new InvisFlip(575, 475, 25));
	map.push_back(new InvisFlip(50, 500, 25));
	map.push_back(new InvisFlip(200, 500, 25));
	map.push_back(new InvisFlip(600, 500, 25));
	map.push_back(new InvisFlip(725, 500, 25));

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
				HP -= 20;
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
		DrawText("Press Space to Start", 275, 350, 25, ORANGE);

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

	m_Player->ResetPos({ 350, 450 });
	enemy[0]->ResetPos({ 175, 200 });
	enemy[1]->ResetPos({ 250, 200 });
	enemy[2]->ResetPos({ 450, 225 });
	enemy[3]->ResetPos({ 425, 325 });
	enemy[4]->ResetPos({ 500, 475 });
	enemy[5]->ResetPos({ 125, 500 });
	enemy[6]->ResetPos({ 675, 500 });

	coins.clear();

	coins.push_back(new Gold(50, 200, 25));
	coins.push_back(new Gold(300, 200, 25));
	coins.push_back(new Gold(400, 225, 25));
	coins.push_back(new Gold(725, 275, 25));
	coins.push_back(new Gold(550, 325, 25));
	coins.push_back(new Gold(725, 375, 25));
	coins.push_back(new Gold(75, 500, 25));
	coins.push_back(new Gold(700, 500, 25));

	//std::cout << "coins are: " << coins.size() << '\n';
	coinCount = coins.size();

}
