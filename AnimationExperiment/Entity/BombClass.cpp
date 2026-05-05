#include<Entity/BombClass.hpp>
#include<System/DetectFloorHitsystem.hpp>
#include<Stage/Room.hpp>

Bomb::Bomb(sf::Vector2f PlayerPosition, int PlayerDirection){
	Position = { PlayerPosition.x, PlayerPosition.y - 12 };
	Direction = PlayerDirection;
	Tex.resize(1);
	Tex[0].loadFromFile("Bomb_Wait.png");
	Sp.setPosition(Position);
	Sp.setOrigin(8, 16);
	Sp.setTexture(Tex[0]);
	Sp.setTextureRect(sf::IntRect(0, 0, 16, 16)); // ‰¼‚ÅOK
	bombstate = wait;
	airstate = jump;
	Velocity = { Direction * 100.0f,-50.0f };
	Bombfriction = 150.0f;
	Bombtimer = 0.f;
	checkover0Speed = 0.f;
	FinishBomb = false;
	HitSize = { 6.0f,17.0f };
	EntityNumber = 2;
}

void Bomb::Inputupdate() {}

void Bomb::Stateupdate() {
	if (Bombtimer >= 2.0f)bombstate = exprode;
}

void Bomb::Hitupdate(float dt, Room& room){

	// --- X ---
	float nextX = Position.x + Velocity.x * dt;
	sf::Vector2f testPos = Position;
	testPos.x = nextX;

	HitInfo hitX = CalcHit(testPos, HitSize, room);

	Position.x = nextX;
	HitPositionFix_X(hitX, &Position, &Velocity, HitSize);

	if (hitX.wallRight) {
		Velocity.x = 100.f;
		Velocity.x *= -0.7;
	}
	if (hitX.wallLeft) {
		Velocity.x = -100.f;
		Velocity.x *= -0.7;
	}


	// --- Y ---
	float nextY = Position.y + Velocity.y * dt;
	testPos = Position;
	testPos.y = nextY;

	HitInfo hitY = CalcHit(testPos, HitSize, room);
	Position.y = nextY;
	HitPositionFix_Y(hitY, &Position, &Velocity, HitSize);

	if (hitY.floor) {
		airstate = onground;
		checkover0Speed = Velocity.x - Direction * Bombfriction * dt;
		if (Direction * std::abs(checkover0Speed) / checkover0Speed == 1)
			Velocity.x -= Direction * Bombfriction * dt;
		else
			Velocity.x = 0;
	}
	else{
		airstate = fall;
	}

}
void Bomb::Positionupdate(float dt) {
	if (bombstate == wait) {
		switch (airstate) {
		case onground:
		case jump:
			break;
		case fall:
			Velocity.y += 200.0f * dt;
			break;
		}
	}
}

void Bomb::Textureupdate(){}

void Bomb::Eventresponce(sf::Event event, Playercontext* Pcon, Room& room) {};

void Bomb::Update(float dt, Room& room,Playercontext* Pcon) {
	Bombtimer += dt;
	Inputupdate();
	Stateupdate();
	Positionupdate(dt);
	Hitupdate(dt, room);
	Textureupdate();
	if(bombstate == exprode){
		FinishBomb = true;
		IsAlive = false;
	}
}

void Bomb::Draw(sf::RenderTexture* canvas) {
	Sp.setPosition(Position);
	canvas->draw(Sp);
}