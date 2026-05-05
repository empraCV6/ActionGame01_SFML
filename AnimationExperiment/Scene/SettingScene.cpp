#include<Scene/SettingScene.hpp>

SettingScene::SettingScene(Gamesystem* Gsystem) : Sceneterminal(Gsystem) {
	Selectnumber = 0;
	BackTx.loadFromFile("Setting_Back.png");
	BackSp.setTexture(BackTx);
	UITx[0].loadFromFile("Setting_Volume_UI.png");
	UITx[1].loadFromFile("Setting_Volumesize_UI.png");
	for (int i = 0; i < 2; i++) {
		UISp[i].setTexture(UITx[i]);
	}
	UISp[0].setPosition(120, 30);
	UISp[1].setPosition(120, 50);
	UISp[1].setTextureRect(sf::IntRect(0, 0, (Gsystem->BGMVolumenumber), 20));
	scenestate = fadeout;
	SceneEnd = false;
	FadeIN = false;
	FadeOUT = true;
	BGMNumber = 1;
	SENumber = 0;
	IsPlayBGM = true;
	IsPlaySE = false;
}

void SettingScene::update(float dt) {
	switch (scenestate) {
	case playing:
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

}

void SettingScene::draw(Gamesystem* Gsystem) {
	Gsystem->canvas.clear(sf::Color::Green);
	Gsystem->canvas.draw(BackSp);
	for (int i = 0; i < 2; i++) {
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

void SettingScene::handleEvent(sf::Event& event, Gamesystem* Gsys) {
	if (scenestate != playing)return;
	if (event.type == sf::Event::KeyPressed) {
		switch (event.key.code) {
		case sf::Keyboard::W:
			if (Selectnumber > 0)Selectnumber--;
			break;
		case sf::Keyboard::S:
			if (Selectnumber < 2)Selectnumber++;
			break;
		case sf::Keyboard::A:
			switch (Selectnumber) {
			case 0:
				if (Gsys->BGMVolumenumber > 0) {
					Gsys->BGMVolumenumber--;
					UISp[1].setTextureRect(sf::IntRect(0, 0, (Gsys->BGMVolumenumber), 20));

				}
				break;
			default:
				break;
			}
			break;
		case sf::Keyboard::D:
			switch (Selectnumber) {
			case 0:
				if (Gsys->BGMVolumenumber < 100) {
					Gsys->BGMVolumenumber++;
					UISp[1].setTextureRect(sf::IntRect(0, 0, (Gsys->BGMVolumenumber), 20));
				}
				break;
			default:
				break;
			}
			break;
		case sf::Keyboard::Space:
			scenestate = fadein;
			FadeIN = true;
			break;
		}
	}
}

bool SettingScene::IsSceneEnd() { return SceneEnd; }

void SettingScene::nextScene(Gamesystem* Gsystem) {
	NextScenenum = 0;
}
