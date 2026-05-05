#include<System/Game.hpp>
#include<Scene/ActionScene.hpp>
#include<Scene/TitleScene.hpp>
#include<Scene/SettingScene.hpp>
#include<System/Gamecontext.hpp>
#include<System/SoundManager.hpp>

//シーン全般の稼働を担当する

void Game() {
	//システム初期化
	Gamesystem Gsystem;
	Playercontext Pcontext;
	Gsystem.Fade.setFillColor(sf::Color(0,0,0,0));
	Gsystem.Fade.setSize({ 256, 224 });
	sf::RenderWindow window(sf::VideoMode{ 256,224 },"Bomb Bomb Break");
	Gsystem.canvas.create(256, 224);
	Gsystem.windowpt = &window;
	sf::Clock frameClock;

	//音声系統
	Gsystem.BGMVolumenumber = 50.f;
	Gsystem.SEVolumenumber = 50.f;
	SoundManager soundmanager;

	//シーン系統
	Sceneterminal* CurrentScene = new TitleScene(&Gsystem);

	//ゲームループ
	while (window.isOpen()) {
		if (CurrentScene->IsSceneEnd()) {
			soundmanager.StopBGM();
			CurrentScene->nextScene(&Gsystem);
			switch (CurrentScene->NextScenenum) {
				delete(CurrentScene);
			case 0:
				CurrentScene = new TitleScene(&Gsystem);
				break;
			case 1:
				CurrentScene = new ActionScene(&Gsystem);
				break;
			case 2:
				CurrentScene = new SettingScene(&Gsystem);
				break;
				
			}
		}
		float dt = frameClock.restart().asSeconds();
		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed)
				window.close();

			CurrentScene->handleEvent(event,&Gsystem);
		}

		CurrentScene->update(dt);
		CurrentScene->draw(&Gsystem);
		soundmanager.setBGM(CurrentScene->BGMNumber);
		soundmanager.setBGMVolume(Gsystem.BGMVolumenumber);
		soundmanager.StartBGM(Gsystem.BGMVolumenumber,CurrentScene->IsPlayBGM);

		if (CurrentScene->SENumber != 0) {
			soundmanager.SetSE(CurrentScene->SENumber, CurrentScene->IsPlaySE);
			soundmanager.StartSE(Gsystem.SEVolumenumber,CurrentScene->IsPlaySE);
			CurrentScene->SENumber = 0;
			CurrentScene->IsPlaySE = false;
		}

		if (!CurrentScene->IsPlayBGM)soundmanager.StopBGM();

		// FPS固定
		float sleepTime = 1/60.f - dt;
		if (sleepTime > 0)
			sf::sleep(sf::seconds(sleepTime));
	}
}