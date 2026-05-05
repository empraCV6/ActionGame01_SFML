#include<Stage/Room.hpp>
#include<System/Gamecontext.hpp>
using json = nlohmann::json;

void Room::loadRoom(json Stagedata,json SummonEnemyData,int roomnumber) {
	Width = Stagedata
		.at("Stage1rooms")
		.at(std::to_string(roomnumber))
		.at("Width")
		.get<int>();

	Height = Stagedata
		.at("Stage1rooms")
		.at(std::to_string(roomnumber))
		.at("Height")
		.get<int>();

	tiles = Stagedata.at("Stage1rooms")
		.at(std::to_string(roomnumber))
		.at("Tiles")
		.get<std::vector<int>>();
}

void Room::Update(float dt, Room& room) {}
void Room::Draw(Gamesystem * Gsys) {}