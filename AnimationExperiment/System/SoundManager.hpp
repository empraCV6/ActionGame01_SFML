#pragma once
#include<SFML/Audio.hpp>

struct SoundManager {
	SoundManager();
	//BGM
	sf::Music BGM;
	void setBGM(int BGMnum);
	void StartBGM(int BGMVolume, bool IsPlayBGM);
	void StopBGM();
	void setBGMVolume(int BGMVolume);

	//SE
	sf::Sound SE;
	sf::SoundBuffer SE_0;//カーソル移動SE
	sf::SoundBuffer SE_1;//カーソル決定SE
	sf::SoundBuffer SE_2;//爆弾投射SE
	sf::SoundBuffer SE_3;//爆発エフェクトSE
	sf::SoundBuffer SE_4;//プレイヤー死亡音
	sf::SoundBuffer SE_5;//カーソル決定SE
	sf::SoundBuffer SE_6;//爆弾投射SE
	sf::SoundBuffer SE_7;

	void SetSE(int SENumber,bool IsPlaySE);
	void StartSE(int SEVolume, bool IsPlaySE);

	//重なり防止用
	bool StopSE;
	//番号確認用
	int CheckSEnum;
};
