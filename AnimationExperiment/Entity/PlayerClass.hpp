#pragma once
#include<Entity/Entityterminal.hpp>
#include<iostream>
#include<System/DetectFloorHitsystem.hpp>

class Player : public Entity {
public:
	Player(sf::Vector2f PPosition);

	//アニメーション系統

	//更新系統
	void Inputupdate() override;
	void Hitupdate(float dt, Room& room) override;
	void Positionupdate(float dt) override;
	void Stateupdate() override;
	void Textureupdate()override;

	//更新統括
	void Update(float dt, Room& room,Playercontext* Pcon) override;

	//その他更新
	void Eventresponce(sf::Event event, Playercontext* Pcon, Room& room) override;
	void Draw(sf::RenderTexture* canvas) override;

private:
	//移動系変数
	float WalkMAXSPEED;
	float WalkFRICTION;
	float Walkdelaytime;
    float JumpMAXSPEED;
	float FallACCELLATE;

	//状態管理
	enum MoveInput { None, Left, Right, Both };
	enum MoveState { stay, walk };
	bool JumpStart;
	bool JumpNow;
	bool IsDamaged;
	MoveState movestate;
	MoveInput input;
};
