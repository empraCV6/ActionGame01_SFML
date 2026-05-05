#pragma once
#include<Scene/Sceneterminal.hpp>

class SettingScene : public Sceneterminal {
public:
	SettingScene(Gamesystem* gamesystem);
	void update(float dt)override;
	void draw(Gamesystem* Gsystem)override;
	bool IsSceneEnd()override;
	void nextScene(Gamesystem* Gsys)override;
	void handleEvent(sf::Event& event, Gamesystem* Gsys)override;

	//@ˆê’â~—pbool
	State scenestate;

private:
	sf::Texture BackTx;
	sf::Sprite BackSp;
	sf::Texture UITx[4];
	sf::Sprite UISp[4];
	int Selectnumber;

};
