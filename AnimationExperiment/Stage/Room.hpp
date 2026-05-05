#pragma once
#include<vector>
#include<fstream>
#include"json.hpp"

struct Gamesystem;

using json = nlohmann::json;

struct Room {

	int Width;
	int Height;
	std::vector<int> tiles;
	void loadRoom(json Stagedata, json SummonEnemyData, int roomnumber);

	void Update(float dt,Room& room);
	void Draw(Gamesystem* Gsys);
};