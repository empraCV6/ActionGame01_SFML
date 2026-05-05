#pragma once

#include<Entity/Entityterminal.hpp>
#include<System/Gamecontext.hpp>

struct Room;

class ExplodeEffect : public Entity {
public:
	ExplodeEffect(sf::Vector2f BombPosition);

	//更新系統
	void Inputupdate() override;
	void Hitupdate(float dt, Room& room) override;
	void Positionupdate(float dt) override;
	void Stateupdate() override;
	void Textureupdate()override;

	//更新統括
	void Update(float dt, Room& room, Playercontext* Pcon) override;

	//その他更新
	void Eventresponce(sf::Event event, Playercontext* Pcon, Room& room)override;
	void Draw(sf::RenderTexture* canvas) override;

private:
	AirState airstate;
	float Explodetimer;
	HitInfo BombHit;
};

