#include<Entity/ExplodeEffectClass.hpp>
#include<Stage/Room.hpp>

ExplodeEffect::ExplodeEffect(sf::Vector2f BombPosition) : Entity(){
	Position = BombPosition;
	Tex.resize(1);
	Tex[0].loadFromFile("Bomb_Explode.png");
	Sp.setPosition(Position);
	Sp.setOrigin(24,48);
	Sp.setTexture(Tex[0]);
	AnimRects.push_back({ 0, 0, 48, 48 });
	AnimRects.push_back({ 48, 0, 48, 48 });
	AnimRects.push_back({ 0, 48, 48, 48 });
	AnimRects.push_back({ 48,48,48,48 });
	FPS = 8;
	MAXFrame = 4;

	HitSize = { 16,47 };
	EntityNumber = 3;
	Explodetimer = 0.f;
	IsAlive = true;
}

void ExplodeEffect::Inputupdate() {}

void ExplodeEffect::Stateupdate(){}

void ExplodeEffect::Hitupdate(float dt,Room& room){}

void ExplodeEffect::Positionupdate(float dt){}

void ExplodeEffect::Textureupdate(){}

void ExplodeEffect::Update(float dt, Room& room, Playercontext* Pcon) {
	Explodetimer += dt;
	if (Explodetimer >= 1.0f)IsAlive = false;
	animation.Animationupdate(dt, FPS, MAXFrame);
	Sp.setTextureRect(AnimRects[animation.FrameNumber]);
}

void ExplodeEffect::Eventresponce(sf::Event event, Playercontext* Pcon, Room& room){}

void ExplodeEffect::Draw(sf::RenderTexture* canvas) {
	canvas->draw(Sp);
}