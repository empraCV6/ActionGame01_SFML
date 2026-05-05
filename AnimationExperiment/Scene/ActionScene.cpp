#include<Scene/ActionScene.hpp>
#include<string>
//ステージでのアクションを担当するシーン
//エンティティ、マップのupdate,drawなどを担当

using json = nlohmann::json;

ActionScene::ActionScene(Gamesystem* Gsystem)
	: Sceneterminal(Gsystem),entitymanager(){

	//ステージのタイルテクスチャ読み込み
	stage.Floortx[0].loadFromFile("Floortile.png");
	stage.Floortx[1].loadFromFile("Spike_Tile.png");
	for (int i = 0; i < 2; i++) {
		stage.Floorsp[i].setTexture(stage.Floortx[i]);
	}
	stage.BackgroundTx.loadFromFile("Stage1_Back.png");
	stage.BackgroundSp.setTexture(stage.BackgroundTx);

	//Jsonファイルからステージ配列、敵の位置を読み込む
	std::ifstream file("Roomconstruct.json");
	file >> Stagedata;
    std::ifstream EnemyFile("SummonEnemyData.json");
	EnemyFile >> SummonEnemyData;
	RoomID = 0;
	stage.FirstLoad(RoomID,SummonEnemyData, Stagedata);

	sf::Vector2f FirstPosition = { 30.f,150.f };
	entitymanager.MakeEntity(0,FirstPosition );
	FadeOUT = true;
	FadeIN = false;
	scenestate = fadeout;

	//BGM
	BGMNumber = 2;
	SENumber = 0;
	IsPlayBGM = true;
	IsPlaySE = false;

	//クリア処理初期化
	font.loadFromFile("PressStart2P-Regular.ttf");
	ClearText.setString("Stage Clear");
	ClearText.setFont(font);
	ClearText.setPosition(0, 110);
	Cleartimer = 0;
}

void ActionScene::update(float dt) {
	if (entitymanager.IsClearStage) {
		Cleartimer += dt;
		if (Cleartimer > 3.0f) {
			SceneEnd = true;
		}
	}
	switch (scenestate) {
	case playing:
		entitymanager.AllEntityUpdate(dt, stage.CurrentRoom, &SENumber,&IsPlaySE);
			switch (entitymanager.Pcon.IsChangebyRoom) {
			case 0:
			case 2:
			case 6:
				break;
			default:
				scenestate = fadein;
				FadeIN = true;
				break;
			}
			if (entitymanager.DeadPlayer) {
				entitymanager.DeadPlayer = false;
				scenestate = fadein;
				FadeIN = true;
			}
		break;
	case fadein:
		if (!FadeIN) {
			switch (entitymanager.Pcon.IsChangebyRoom) {
			case 4://ひとつ前の部屋に戻る
				RoomID -= 1;
				stage.load(RoomID, SummonEnemyData, Stagedata);
				break;
			case 3://次の部屋に進む
				RoomID += 1;
				stage.load(RoomID, SummonEnemyData, Stagedata);
				break;
			default:
				std::cout <<"restart";
				RoomID = 0;
				stage.load(RoomID, SummonEnemyData, Stagedata);
				break;
			}
			//プレイヤーエンティティの再生成
			sf::Vector2f NextPlayerPosition;
			//SE解放
			
			switch(entitymanager.Pcon.IsChangebyRoom){
			case 4:
				NextPlayerPosition.x = Stagedata
					.at("Stage1rooms")
					.at(std::to_string(RoomID))
					.at("ReturnPosition")
					.at("x")
					.get<int>();
				NextPlayerPosition.y = Stagedata
					.at("Stage1rooms")
					.at(std::to_string(RoomID))
					.at("ReturnPosition")
					.at("y")
					.get<int>();
				break;
			case 3:
				NextPlayerPosition.x = Stagedata
					.at("Stage1rooms")
					.at(std::to_string(RoomID))
					.at("ComePosition")
					.at("x")
					.get<int>();
				NextPlayerPosition.y = Stagedata
					.at("Stage1rooms")
					.at(std::to_string(RoomID))
					.at("ComePosition")
					.at("y")
					.get<int>();
				break;
			default:
				NextPlayerPosition.x = Stagedata
					.at("Stage1rooms")
					.at(std::to_string(0))
					.at("ComePosition")
					.at("x")
					.get<int>();
				NextPlayerPosition.y = Stagedata
					.at("Stage1rooms")
					.at(std::to_string(0))
					.at("ComePosition")
					.at("y")
					.get<int>();
				break;
			}
				if (entitymanager.Pcon.IsChangebyRoom != 6) {
					entitymanager.ClearEntities();
					entitymanager.MakeEntity(0, NextPlayerPosition);
					entitymanager.Pcon.Bombscreenlimit = 1;
					//Enemy生成
					auto& room = SummonEnemyData["Stage1rooms"][std::to_string(RoomID)];
					for (auto& e : room["Enemy"]) {
						MakeEnemyData MED;
						MED.EnemyType = e["Type"];
						MED.MakePosition.x = e["x"];
						MED.MakePosition.y = e["y"];
						entitymanager.MakeEntity(MED.EnemyType, MED.MakePosition);
					}
				}
			scenestate = fadeout;
			FadeOUT = true;
		}
		break;
	case fadeout:
		if (!FadeOUT) {
			scenestate = playing;
		}
		break;
	}
}

void ActionScene::draw(Gamesystem* Gsystem) {
	Gsystem->canvas.clear(sf::Color::Green);
	stage.Drawstage(Gsystem);
	entitymanager.AllEntityDraw(&Gsystem->canvas);
	if (FadeIN)Gsystem->FadeINProcess(Gsystem, &FadeIN);
	if (FadeOUT)Gsystem->FadeOUTProcess(Gsystem, &FadeOUT);
	if (entitymanager.IsClearStage)Gsystem->canvas.draw(ClearText);
	Gsystem->canvas.display();
	sf::Sprite canvassp(Gsystem->canvas.getTexture());
	canvassp.setPosition(0.f, 0.f);
	Gsystem->windowpt->draw(canvassp);
	Gsystem->windowpt->display();
}

bool ActionScene::IsSceneEnd() { return SceneEnd; }

void ActionScene::nextScene(Gamesystem* Gsys) {}

void ActionScene::handleEvent(sf::Event& event, Gamesystem* Gsys) {
	if (event.type == sf::Event::KeyPressed){
		entitymanager.AllEntityEventResponce(event, stage.CurrentRoom,&SENumber);
	}
}