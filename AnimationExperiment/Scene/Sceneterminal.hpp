#pragma once
#include<System/Gamecontext.hpp>

class Sceneterminal {
protected:
	Gamesystem* sys;
	bool SceneEnd = false;
public:
	Sceneterminal(Gamesystem* gamesystem)
		: sys(gamesystem){ }
	virtual void update(float dt) = 0;
	virtual void draw(Gamesystem* sys) = 0;
	virtual bool IsSceneEnd() = 0;
	virtual void nextScene(Gamesystem* Gsys) = 0;
	virtual void handleEvent(sf::Event& event, Gamesystem* Gsys) {};

	//フェード関連
	bool FadeIN;
	bool FadeOUT;
	enum State{playing,stop,fadein,fadeout};

	//NextScene用番号
	int NextScenenum;

	//BGM,SE呼び出し番号
	int BGMNumber;
	int SENumber;

	bool IsPlayBGM;
	bool IsPlaySE;
};