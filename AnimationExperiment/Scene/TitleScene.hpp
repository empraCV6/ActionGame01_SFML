#pragma once
#include<Scene/Sceneterminal.hpp>


class TitleScene : public Sceneterminal {
public:
	TitleScene(Gamesystem* gamesystem);
	void update(float dt)override;
	void draw(Gamesystem* Gsystem)override;
	bool IsSceneEnd()override;
	void nextScene(Gamesystem* Gsys)override;
	void handleEvent(sf::Event& event, Gamesystem* Gsys)override;

	//@ˆê’â~—p
	State scenestate;

private:
	sf::Texture TitleTex;
	sf::Sprite TitleSp;
	sf::Texture UITex[3];
	sf::Sprite UISp[3];
	int Selectnumber;

};
