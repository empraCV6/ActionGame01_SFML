#include<Entity/EntityManager.hpp>
#include<Entity/Entityterminal.hpp>
#include<Entity/PlayerClass.hpp>
#include<Entity/BombClass.hpp>
#include<Entity/ExplodeEffectClass.hpp>
#include<Entity/Enemy1Class.hpp>
#include<Entity/Enemy2Class.hpp>
#include<System/Gamecontext.hpp>
#include<Stage/Room.hpp>

EntityManager::EntityManager(){
	//一度初期化
	IsClearStage = false;
	entities.clear();
	//entities.push_back(new Player());
	Pcon.Bombposses = 50;
	Pcon.BombMAXposses = 51;
	Pcon.Bombscreenlimit = 1;
	Pcon.makeBomb = false;

	Bomb_Make_SE.loadFromFile("Bomb_Make_SE.wav");
	ExplodeEffect_SE.loadFromFile("ExplodeEffect_SE.wav");
	Player_Dead_SE.loadFromFile("Player_Dead_SE.wav");
}
void EntityManager::AllEntityCheckAlive(int* SENumber) {
	for (size_t i = 0; i < entities.size(); ) {
		if (!entities[i]->IsAlive) {
			if (entities[i]->EntityNumber == 2) {
				//爆風生成
				Pcon.Bombposses++;
				Pcon.Bombscreenlimit++;
				entities.push_back(std::make_unique<ExplodeEffect>(entities[i]->Position));
				*SENumber = 3;
			}
			if (entities[i]->EntityNumber == 1) {
				DeadPlayer = true;
				std::cout << "しんだ";
			}
			std::swap(entities[i], entities.back());
			entities.pop_back();
			if (entities.empty())return;
		}
		else {
			i++;
		}
	}
}

void EntityManager::AllEntityDraw(sf::RenderTexture* canvas) {
	for (auto& e : entities) {
		e->Draw(canvas);
	}
}

void EntityManager::AllEntityEventResponce(sf::Event event,Room& room, int* SENumber) {
	//初期化の関係で[0]は必ずPlayer
	for (auto& e : entities) {
		e->Eventresponce(event,&Pcon,room);
	}
	if (Pcon.makeBomb) {
		entities.push_back(std::make_unique<Bomb>(Pcon.SpawnBombCoordinates,Pcon.BombDirectionFromPlayer));
		Pcon.makeBomb = false;
		*SENumber = 2;
	}
}

void EntityManager::ClearEntities() { entities.clear(); }

void EntityManager::MakeEntity(int EntityType, sf::Vector2f Position) {
	switch (EntityType) {
	case 0:
		//プレイヤー生成
		entities.push_back(std::make_unique<Player>(Position));
		break;
	case 10:
		//エネミー1生成　カプセルマン
		entities.push_back(std::make_unique<Enemy1>(Position));
		break;
	case 11:
		//エネミー2生成　タイヤマン
		entities.push_back(std::make_unique<Enemy2>(Position));
		break;
	}
}

void EntityManager::DetectEntityEffect(int* SENumber,bool* IsPlaySE) {
	for (auto& a : entities) {
		if (a->EntityNumber != 0) {
			for (auto& b : entities) {
				if (a != b) {
					if (a->Position.x + a->HitSize.x >= b->Position.x - b->HitSize.x
						&& a->Position.x - a->HitSize.x <= b->Position.x + b->HitSize.x
						&& a->Position.y - a->HitSize.y <= b->Position.y
						&& a->Position.y >= b->Position.y - b->HitSize.y) {
						switch (a->EntityNumber) {
						case 1://Playerの場合
							if (b->EntityNumber == 0 && b->attackstate != Entity::damaged) {
								a->attackstate = Entity::damaged;
							}
							break;
						case 2://Bombの場合
							if (b->EntityNumber == 0) {
								b->attackstate = Entity::damaged;
								a->IsAlive = false;
								*SENumber = 3;
								*IsPlaySE = true;
							}
							break;
						case 3:
							if (b->EntityNumber == 0) {
								b->attackstate = Entity::damaged;
							}
						}
					}

				}
			}
		}
	}
	if (!entities.empty() && entities[0]->attackstate == Entity::damaged) {
		*SENumber = 4;
		*IsPlaySE = true;
	}
}

void EntityManager::AllEntityUpdate(float dt, Room& room, int* SENumber,bool* IsPlaySE) {
	for (auto& e : entities) {
		e->Update(dt, room, &Pcon);
	}
	if (!entities.empty() && entities[0]->Stageclear) {
		IsClearStage = true;
	}
	DetectEntityEffect(SENumber,IsPlaySE);
	AllEntityCheckAlive(SENumber);
}