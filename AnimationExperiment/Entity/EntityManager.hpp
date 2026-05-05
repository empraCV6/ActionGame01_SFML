#pragma once
#include<SFML/Graphics.hpp>
#include<vector>
#include<System/Gamecontext.hpp>
#include<SFML/Audio.hpp>

//Entityを総括して保持、制御するクラス

//room,Entityterminalのincludeは重いので仮宣言
struct Room;
class Entity;

class EntityManager {
public:
	EntityManager();
	//エンティティの削除系統
	void ClearEntities();
	void AllEntityCheckAlive(int* SENumber);
	//エンティティの生成系統
	void MakeEntity(int EnemyType, sf::Vector2f Position);
	//エンティティの更新系統
	void AllEntityUpdate(float dt, Room& room, int* SENumber,bool* IsPlaySE);
	void AllEntityDraw(sf::RenderTexture* canvas);
	void AllEntityEventResponce(sf::Event event,Room& room, int* SENumber);
	void DetectEntityEffect(int* SENumber,bool* IsPlaySE);


	//プレイヤー死亡判定
	bool DeadPlayer;

	//クリア判定
	bool IsClearStage;

	Playercontext Pcon;
private:
	std::vector<std::unique_ptr<Entity>> entities;
	//効果音
	sf::SoundBuffer Bomb_Make_SE;
	sf::SoundBuffer ExplodeEffect_SE;
	sf::SoundBuffer Player_Dead_SE;
	sf::Sound sound;
};