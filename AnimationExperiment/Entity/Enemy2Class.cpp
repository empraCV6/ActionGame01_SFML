#include<Entity/Enemy2Class.hpp>

Enemy2::Enemy2(sf::Vector2f MakePosition) : Enemy() {
	//アニメーション関連
	Tex.resize(2);
	Tex[0].loadFromFile("Tireman_walk.png");
	Tex[1].loadFromFile("Tireman_damaged.png");
	Sp.setTexture(Tex[0]);
	Sp.setOrigin(12, 24);
	Position = MakePosition;
	Direction = -1;
	Sp.setScale(Direction, 1);

	FPS = 10;
	MAXFrame = 2;

	AnimRects.push_back({ 0, 0, 24, 24 });
	AnimRects.push_back({ 24, 0, 24, 24 });
	AnimRects.push_back({ 0, 24, 24, 24 });
	AnimRects.push_back({ 24, 24, 24, 24 });
	//ステータス関連
	Velocity = { -70.0f,0.f };
	HitSize = { 10,23 };
	FallAccellate = 900.0f;
}

void Enemy2::Inputupdate() {}

void Enemy2::Stateupdate() {

}

void Enemy2::Hitupdate(float dt, Room& room) {
	if (attackstate == damaged)return;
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
	Velocity.x = 70.f * Direction;
	Sp.setScale(Direction, 1);
}

void Enemy2::Positionupdate(float dt) {
	if (airstate == fall) {
		Velocity.y += FallAccellate * dt;
	}
	else Velocity.y = 0.f;

	if (attackstate != damaged)
		Position += Velocity * dt;
	else {
		DeadTimer += dt;
		if (DeadTimer >= 1.0f)IsAlive = false;
	}
}

void Enemy2::Textureupdate() {
	if (attackstate == damaged) {
		Sp.setTexture(Tex[1]);
	}
}

void Enemy2::Update(float dt, Room& room,Playercontext* Pcon) {
	Hitupdate(dt, room);
	Positionupdate(dt);
	Textureupdate();
	animation.Animationupdate(dt, FPS, MAXFrame);
	Sp.setTextureRect(AnimRects[animation.FrameNumber]);
}

void Enemy2::Eventresponce(sf::Event event, Playercontext* Pcon, Room& room) {
	Direction = Pcon->PlayerDirection;
}