#pragma once
#include<iostream>
#include<Scene/Sceneterminal.hpp>
#include <System/MakeStageSystem.hpp>
#include<Entity/BombClass.hpp>
#include<Entity/Enemy1Class.hpp>
#include<Entity/EntityManager.hpp>
#include"json.hpp"


class ActionScene : public Sceneterminal {
public:
	ActionScene(Gamesystem* gamesystem);
	EntityManager entitymanager;
	void update(float dt)override;
	void draw(Gamesystem* Gsystem)override;
	bool IsSceneEnd()override;
	void nextScene(Gamesystem* Gsys)override;
	void handleEvent(sf::Event& event,Gamesystem* Gsys)override;

	//ステージ
	Stage stage;
	json Stagedata;
	json SummonEnemyData;
	int RoomID;

	//　一時停止用
	State scenestate;

	//クリア画面表示用タイマー
	float Cleartimer;
	//クリア表記
	sf::Text ClearText;
	sf::Font font;

};

struct MakeEnemyData {
	sf::Vector2f MakePosition;
	int EnemyType;
};