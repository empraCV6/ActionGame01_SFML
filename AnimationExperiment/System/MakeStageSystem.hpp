#pragma once
#include<Stage/Room.hpp>
#include<SFML/Graphics.hpp>
//ステージの描画、更新を担当

struct Gamesystem;

class Stage {
public:
	void FirstLoad(int roomID, json SummonEnemyData, json Stagedata);
	void load(int roomID, json SummonEnemyData, json stagedata);
	void Drawstage(Gamesystem* sys);
	sf::Texture Floortx[4];
	sf::Sprite Floorsp[4];
	sf::Texture BackgroundTx;
	sf::Sprite BackgroundSp;
	Room CurrentRoom;
private:
};
