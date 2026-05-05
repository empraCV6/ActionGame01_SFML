#pragma once
#include<Entity/Entityterminal.hpp>

struct Room;


class Enemy : public Entity {
	public:
	//更新系統
	void Inputupdate() override;
	void Hitupdate(float dt, Room& room) override;
	void Positionupdate(float dt) override;

	//更新統括
	void Update(float dt, Room& room,Playercontext* Pcon) override;

	//その他更新
	void Eventresponce(sf::Event event, Playercontext* Pcon, Room& room) override;
	void Draw(sf::RenderTexture* canvas) override;
};
