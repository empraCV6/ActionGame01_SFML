#include<Entity/EnemyClass.hpp>
#include<Stage/Room.hpp>
#include<System/Gamecontext.hpp>


void Enemy::Draw(sf::RenderTexture* canvas) {
	Sp.setPosition(Position);
	canvas->draw(Sp);
}
void Enemy::Inputupdate(){}
void Enemy::Hitupdate(float dt, Room& room){}
void Enemy::Positionupdate(float dt){}

//更新統括
void Enemy::Update(float dt, Room& room,Playercontext* Pcon){}

//その他更新
void Enemy::Eventresponce(sf::Event event, Playercontext* Pcon, Room& room){}