#include<Entity/PlayerClass.hpp>
#include<System/DetectFloorHitsystem.hpp>
#include<iostream>


Player::Player(sf::Vector2f PPosition){
	//ステータス初期化
	WalkMAXSPEED = 80.f;
	WalkFRICTION = 500.0f;
	Walkdelaytime = 0.f;
	JumpMAXSPEED = 300.f;
	FallACCELLATE = 900.0f;
	Direction = 1;

	//基礎ステータス初期化
	movestate = stay;
	airstate = onground;
	attackstate = none;
	IsDamaged = false;
	EntityNumber = 1;
	input = None;//移動キーボードの状態判別
	JumpStart = false;
	JumpNow = false;
	Position = PPosition;
	Velocity = { 0.f,0.f };
	HitSize = { 4.0f,23.0f };
	Sp.setOrigin(12,24);

	//テクスチャ、スプライト
	FPS = 1;
	MAXFrame = 4;
	AnimRects.push_back({ 0, 0, 24, 24 });
	AnimRects.push_back({ 24, 0, 24, 24 });
	AnimRects.push_back({ 0, 24, 24, 24 });
	AnimRects.push_back({ 24, 24, 24, 24 });

	Tex.resize(5);
	Tex[0].loadFromFile("Playerwalk.png");
	Tex[1].loadFromFile("Playerstay.png");
	Tex[2].loadFromFile("Playerjump.png");
	Tex[3].loadFromFile("Playerfall.png");
	Tex[4].loadFromFile("Player_Damaged.png");
}
void Player::Inputupdate() {
	//movestateで横移動の状態、
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) && sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		input = Both;
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		input = Right;
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		input = Left;
	else
		input = None;
}

void Player::Stateupdate() {
	switch (input) {
	case Right:
	case Left: {
		movestate = walk;
		if (input == Right)Direction = 1;
		else               Direction = -1;
		break;
	   }
	default: {
		movestate = stay;
		break;
	   }
	}

	switch (airstate) {
	case onground:
		break;
	case jump:
		if (Velocity.y > 0)
			airstate = fall;
		break;
	case fall:
		break;
	}
	if (attackstate == damaged) {
		if (IsDamaged == false) {
			Velocity.y = -JumpMAXSPEED;
			IsDamaged = true;
		}
	}
}

void Player::Positionupdate(float dt) {
	switch (attackstate) {
	case none:
	case attack:
		//X軸移動系統
		//歩行
		if (movestate == walk) {
			Walkdelaytime += dt;
			switch (input) {
			case Right:
				if (Walkdelaytime >= 0.2f || airstate != onground)
					Velocity.x = WalkMAXSPEED;
				else
					Velocity.x = 20.f;
				break;
			case Left:
				if (Walkdelaytime >= 0.2f || airstate != onground)
					Velocity.x = -WalkMAXSPEED;
				else
					Velocity.x = -20.f;
				break;
			default:
				Velocity.x = 0.f;
				break;
			}
		}
		//摩擦による速度減少
		else {
			if (Velocity.x > 0.f) {
				Velocity.x -= WalkFRICTION * dt;
				if (Velocity.x < 0.2f) {
					Velocity.x = 0.f;
					Walkdelaytime = 0.f;
				}
			}
			else if (Velocity.x < 0.f) {
				Velocity.x += WalkFRICTION * dt;
				if (Velocity.x > 0.2f) {
					Velocity.x = 0.f;
					Walkdelaytime = 0.f;
				}
			}
		}

		//Y軸移動系統
		switch (airstate) {
		case onground:
			JumpStart = true;
			JumpNow = false;
			break;
		case jump:
			if (JumpStart) {
				Velocity.y = -JumpMAXSPEED;
				JumpStart = false;
			}
			Velocity.y += FallACCELLATE * dt;
			break;
		case fall:
			Velocity.y += FallACCELLATE * dt;
		}

		break;
	case damaged:
		Velocity.y += FallACCELLATE * dt;
		if (Position.y + Velocity.y * dt < 224) {
			Position.y += Velocity.y * dt;
		}
		else {
			Position.y = 224;
			IsAlive = false;
			std::cout << "dead";

		}
		break;
	}
}

void Player::Hitupdate(float dt, Room& room) {
	switch (attackstate) {
	case none:
	case attack: {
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


		// 状態更新
		if (hitY.floor) {
			airstate = onground;
		}
		else if (!hitY.floor && Velocity.y >= 0) {
			airstate = fall;
		}
		if (hitY.roof) {
			airstate = fall;
		}
		break;
	  }
	case damaged: {
		break;
	  }
	}
}

void Player::Textureupdate() {
	switch (movestate) {
	case stay: {
		Sp.setTexture(Tex[1]);
		FPS = 2;
		MAXFrame = 4;
		break;
	  }
	case walk: {
		Sp.setTexture(Tex[0]);
		FPS = 12;
		MAXFrame = 4;
		break;
	  }
	}
	switch (airstate) {
	case onground: {
		break;
	  }
	case jump: {
		Sp.setTexture(Tex[2]);
		FPS = 1;
		MAXFrame = 0;
		break;
	  }
	case fall: {
		Sp.setTexture(Tex[3]);
		FPS = 1;
		MAXFrame = 0;
		break;
	  }
	}
	if (attackstate == damaged) {
		Sp.setTexture(Tex[4]);
		FPS = 1;
		MAXFrame = 0;
	}
}

void Player::Draw(sf::RenderTexture* canvas) {
	Sp.setPosition(Position);
	Sp.setTextureRect(AnimRects[animation.FrameNumber]);
	Sp.setScale(Direction, 1);
	canvas->draw(Sp);
}

void Player::Eventresponce(sf::Event event, Playercontext* Pcon,Room& room) {
	//爆弾発生判定
	if (event.type == sf::Event::KeyPressed) {
		if (event.key.code == sf::Keyboard::K && Pcon->Bombposses > 0 && Pcon->Bombscreenlimit > 0) {
			Pcon->SpawnBombCoordinates = Position;
			Pcon->BombDirectionFromPlayer = Direction;
			Pcon->makeBomb = true;
			Pcon->Bombposses--;
			Pcon->Bombscreenlimit--;
		}

		if (event.key.code == sf::Keyboard::J && !JumpNow && airstate == onground) {
			airstate = jump;
			JumpNow = true;
			JumpStart = true;
		}
	}
}

void Player::Update(float dt, Room& room,Playercontext* Pcon) {
	Inputupdate();
	Stateupdate();
	Positionupdate(dt);
	Hitupdate(dt, room);
	Textureupdate();
	animation.Animationupdate(dt, FPS,MAXFrame);
	//エリア移動判定
	if (attackstate != damaged) {
		Pcon->IsChangebyRoom = DetectChangeFloor(Position, HitSize, room);
		if (Pcon->IsChangebyRoom == 2 && attackstate != damaged) {
			attackstate = damaged;
		}
		if (Pcon->IsChangebyRoom == 6 && attackstate != damaged) {
			Stageclear = true;
		}
		//プレイヤーの向き渡し
		Pcon->PlayerDirection = Direction;
	}
}