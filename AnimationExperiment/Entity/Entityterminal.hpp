#pragma once
#include<SFML/Graphics.hpp>
#include<vector>
#include<System/DetectFloorHitsystem.hpp>
#include<animation.hpp>

struct Room;
struct Gamesystem;
struct Playercontext;

class Entity {
public:
	//移動系統
	sf::Vector2f Position;
	sf::Vector2f Velocity;
	sf::Vector2f HitSize;
	int Direction;
	float FallAccellate;

	//更新系統
	virtual void Inputupdate() = 0;
	virtual void Hitupdate(float dt, Room& room) = 0;
	virtual void Positionupdate(float dt) = 0;
	virtual void Stateupdate() = 0;
	virtual void Textureupdate() = 0;

	//更新統括
	virtual void Update(float dt, Room& room,Playercontext * Pcon) = 0;

	//その他更新
	virtual void Eventresponce(sf::Event event,Playercontext* Pcon, Room& room) = 0;
	virtual void Draw(sf::RenderTexture* canvas) = 0;

	//Player用クリア伝達
	bool Stageclear;

	//状態
	enum AirState { onground, jump, fall };
	enum Attackstate { none, attack, damaged };
	float DeadTimer = 0;

	AirState airstate;
	Attackstate attackstate;
	bool IsAlive = true;
	bool IsDefeated = false;
	int EntityNumber = 0;
	//0->Enemy,1->Player,2->Bomb
	
	//テクスチャ、スプライト
	std::vector<sf::Texture> Tex;
	sf::Sprite Sp;

	//アニメーション関連
	Animation animation;
	int FPS;
	int MAXFrame;
	std::vector<sf::IntRect> AnimRects;
	
};