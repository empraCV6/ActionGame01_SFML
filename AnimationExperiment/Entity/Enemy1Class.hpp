#pragma once
#include<Entity/EnemyClass.hpp>

struct Room;

class Enemy1 : public Enemy {
public:
	Enemy1(sf::Vector2f MakePosition);
	//更新系統
	void Inputupdate() override;
	void Hitupdate(float dt, Room& room) override;
	void Positionupdate(float dt) override;
	void Stateupdate() override;
	void Textureupdate()override;

	//更新統括
	void Update(float dt, Room& room,Playercontext* Pcon) override;

	//その他更新
	void Eventresponce(sf::Event event, Playercontext* Pcon, Room& room) override;
};
