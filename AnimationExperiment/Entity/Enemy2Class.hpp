#pragma once
#include<Entity/EnemyClass.hpp>

class Enemy2 : public Enemy {
public:
	Enemy2(sf::Vector2f MakePosition);
	void Inputupdate() override;
	void Hitupdate(float dt, Room& room) override;
	void Positionupdate(float dt) override;
	void Stateupdate() override;
	void Textureupdate()override;

	//更新統括
	void Update(float dt, Room& room,Playercontext* Pcon) override;

	//その他更新
	void Eventresponce(sf::Event event, Playercontext* Pcon, Room& room) override;
private:
};
