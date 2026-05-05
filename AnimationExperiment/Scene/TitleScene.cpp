#include<Scene/TitleScene.hpp>

TitleScene::TitleScene(Gamesystem* Gsystem)
	: Sceneterminal(Gsystem) {
	//UIテクスチャの読み込み
	TitleTex.loadFromFile("Title_Logo.png");
	UITex[0].loadFromFile("Title_UI_Start.png");
	UITex[1].loadFromFile("Title_UI_Setting.png");
	UITex[2].loadFromFile("Title_UI_Pick.png");

	//UIテクスチャをスプライトへ
	TitleSp.setTexture(TitleTex);
	for (int i = 0; i < 3; i++) {
		UISp[i].setTexture(UITex[i]);
	}

	//シーン環境初期化
	SceneEnd = false;
	Selectnumber = 0;
	FadeIN = false;
	FadeOUT = true;

	//BGM
	BGMNumber = 0;
	SENumber = 0;
	IsPlayBGM = true;
	IsPlaySE = false;
}

void TitleScene::update(float dt) {
	switch (scenestate) {
	case playing:
		for (int i = 0; i < 2; i++) {
			if (i != Selectnumber)UISp[i].setPosition(150, 20 + i * 20);
			else {
				UISp[i].setPosition(130, 20 + i * 20);
				UISp[2].setPosition(110, 20 + i * 20);
			}
		}
		break;
	case fadein:
		if (!FadeIN) {
			SceneEnd = true;
		}
		break;
	case fadeout:
		if (!FadeOUT)scenestate = playing;
		break;
	}

};

void TitleScene::draw(Gamesystem* Gsystem) {
	Gsystem->canvas.clear(sf::Color::Green);
	Gsystem->canvas.draw(TitleSp);
	for (int i = 0; i < 3; i++) {
		Gsystem->canvas.draw(UISp[i]);
	}
	if (scenestate == fadein)Gsystem->FadeINProcess(Gsystem, &FadeIN);
	if (FadeOUT)Gsystem->FadeOUTProcess(Gsystem, &FadeOUT);
	Gsystem->canvas.display();
	sf::Sprite canvassp(Gsystem->canvas.getTexture());
	canvassp.setPosition(0.f, 0.f);
	Gsystem->windowpt->draw(canvassp);
	Gsystem->windowpt->display();
}

void TitleScene::handleEvent(sf::Event& event, Gamesystem* Gsys) {
	if (scenestate != playing)return;
	if (event.type == sf::Event::KeyPressed) {
		switch (event.key.code) {
		case sf::Keyboard::W:
			if (Selectnumber > 0)Selectnumber--;
			break;
		case sf::Keyboard::S:
			if (Selectnumber < 1)Selectnumber++;
			break;
		case sf::Keyboard::Space:
			scenestate = fadein;
			FadeIN = true;
			break;
		}
	}
}

bool TitleScene::IsSceneEnd() {return SceneEnd;}

void TitleScene::nextScene(Gamesystem* Gsystem) {
	IsPlayBGM = false;
	switch (Selectnumber) {
	case 0:
		//1:ActionScene
		NextScenenum = 1;
		break;
	case 1:
		//2:SettingScene
		NextScenenum = 2;
		break;
	case 2:
		break;
	}
}



