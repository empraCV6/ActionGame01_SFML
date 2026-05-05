#pragma once
#include<vector>
#include<SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include"json.hpp"

using json = nlohmann::json;

struct Playercontext {
	//ボム関連
	int Bombposses;
	int BombMAXposses;
	int Bombscreenlimit;
	int BombDirectionFromPlayer;
	sf::Vector2f SpawnBombCoordinates;
	bool makeBomb;
	//プレイヤー視線方向
	int PlayerDirection;

	//ステージからの影響判定
	// 1->次の部屋　2->前の部屋　3->死亡
	int IsChangebyRoom;
};

struct Gamesystem {
	//描画系統
	sf::RenderTexture canvas;
	sf::RenderWindow* windowpt;
	sf::RectangleShape Fade;
	float Fadevalue;

	//設定系統
	int BGMVolumenumber;
	int SEVolumenumber;


	void FadeINProcess(Gamesystem* Gsystem, bool* FadeIN);
	void FadeOUTProcess(Gamesystem* Gsystem, bool* FadeOUT);

};
