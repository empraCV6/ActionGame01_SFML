#include<Entity/Enemy1Class.hpp>
#include <Stage/Room.hpp>

Enemy1::Enemy1(sf::Vector2f MakePosition) : Enemy(){
	//アニメーション関連
	Tex.resize(2);
	Tex[0].loadFromFile("CPboy_walk.png");
	Tex[1].loadFromFile("CPboy_damaged.png");
	Sp.setTexture(Tex[0]);
	Sp.setOrigin(12, 24);
	Position = MakePosition;
	Direction = -1;
	FallAccellate = 900.f;
	Sp.setScale(Direction, 1);

	FPS = 3;
	MAXFrame = 2;

	AnimRects.push_back({ 0, 0, 24, 24 });
	AnimRects.push_back({ 24, 0, 24, 24 });
	AnimRects.push_back({ 0, 24, 24, 24 });
	AnimRects.push_back({ 24, 24, 24, 24 });
	//ステータス関連
	Velocity = { -50.0f,0.f };
	HitSize = { 10,23 };
	EntityNumber = 0;

}
void Enemy1::Inputupdate(){}

void Enemy1::Stateupdate() {}

void Enemy1::Hitupdate(float dt, Room& room) {
	switch (attackstate) {
	case none:
	case attack:
	{
		// --- X ---
		float nextX = Position.x + Velocity.x * dt;
		sf::Vector2f testPos = Position;
		testPos.x = nextX;

		HitInfo hitX = CalcHit(testPos, HitSize, room);

		Position.x = nextX;
		HitPositionFix_X(hitX, &Position, &Velocity, HitSize);


		// --- Y ---
		float nextY = Position.y + Velocity.y * dt;
		testPos = Position;
		testPos.y = nextY;

		HitInfo hitY = CalcHit(testPos, HitSize, room);

		Position.y = nextY;
		HitPositionFix_Y(hitY, &Position, &Velocity, HitSize);

		if (hitY.floor) {
			airstate = onground;
		}
		else if (!hitY.floor && Velocity.y >= 0) {
			airstate = fall;
		}
		if (hitY.roof) {
			airstate = fall;
		}

		if (hitX.wallLeft || hitX.wallRight) {
			Direction *= -1;
			Velocity.x = 50.0f * Direction;
			Sp.setScale(Direction, 1);
		}
		break;
	}
	case damaged:
		break;
	}
}

void Enemy1::Positionupdate(float dt){
	if (airstate == fall) {
		Velocity.y += FallAccellate * dt;
	}
	else Velocity.y = 0.f;


	if (attackstate == damaged) DeadTimer += dt;
	if (DeadTimer >= 1.0f) IsAlive = false;
}

void Enemy1::Textureupdate() {
	if (attackstate == damaged) {
		MAXFrame = 1;
		Sp.setTexture(Tex[1]);
	}
}

void Enemy1::Update(float dt, Room& room,Playercontext* Pcon) {
	Hitupdate(dt, room);
	Positionupdate(dt);
	Textureupdate();
	animation.Animationupdate(dt, FPS, MAXFrame);
	Sp.setTextureRect(AnimRects[animation.FrameNumber]);
}

void Enemy1::Eventresponce(sf::Event event, Playercontext* Pcon, Room& room){}