#pragma once
#include<Entity/Entityterminal.hpp>
#include<System/Gamecontext.hpp>

struct Room;

class Bomb : public Entity {
public:
	Bomb(sf::Vector2f PlayerPosition, int PlayerDirection);

	//更新系統
	void Inputupdate() override;
	void Hitupdate(float dt, Room& room) override;
	void Positionupdate(float dt) override;
	void Stateupdate() override;
	void Textureupdate()override;

	//更新統括
	void Update(float dt,Room& room,Playercontext* Pcon) override;

	//その他更新
	void Eventresponce(sf::Event event, Playercontext* Pcon, Room& room)override;
	void Draw(sf::RenderTexture* canvas) override;

private:
	enum Bombstate { wait, exprode };
	Bombstate bombstate;
	AirState airstate;
	float Bombfriction;
	float Bombtimer;
	float checkover0Speed;
	bool FinishBomb;

};