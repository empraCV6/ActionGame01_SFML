#include<System/SoundManager.hpp>

SoundManager::SoundManager() {

		SE_1.loadFromFile("Decision_SE.wav");
		SE_2.loadFromFile("Bomb_Make_SE.wav");
		SE_3.loadFromFile("ExplodeEffect_SE.wav");
		SE_4.loadFromFile("Player_Dead_SE.wav");
		SE_5.loadFromFile("Decision_SE.wav");
		SE_6.loadFromFile("Scroll_SE.wav");
		SE_7.loadFromFile("Decision_SE.wav");

		StopSE = false;
}

void SoundManager::setBGM(int BGMNumber) {
	if (BGM.getStatus() != sf::Music::Playing) {
		switch (BGMNumber) {
		case 0://TitleBGM
			BGM.openFromFile("BBB_Title.wav");
			break;
		case 1://SettingBGM
			BGM.openFromFile("BBB_Setting.wav");
			break;
		case 2://StageBGM
			BGM.openFromFile("BBB_Stage1.wav");
			break;
		default:
			break;
		}
	}
}

void SoundManager::StartBGM(int BGMVolume, bool IsPlayBGM){
	if (BGM.getStatus() != sf::Music::Playing)
	{
		BGM.setVolume(BGMVolume);
		BGM.setLoop(true);
		BGM.play();
		IsPlayBGM = false;
	}
}

void SoundManager::StopBGM() { BGM.stop(); }

void SoundManager::setBGMVolume(int Volumenumber) { BGM.setVolume(Volumenumber); }

void SoundManager::SetSE(int SENumber,bool IsPlaySE) {
	if ((SE.getStatus() != sf::Sound::Playing || IsPlaySE) && !StopSE) {
		switch (SENumber) {
		case 0:
			break;
		case 1:
			SE.setBuffer(SE_1);
			break;
		case 2:
			SE.setBuffer(SE_2);
			break;
		case 3:
			SE.setBuffer(SE_3);
			break;
		case 4:
			SE.setBuffer(SE_4);
			break;
		case 5:
			SE.setBuffer(SE_5);
			break;
		case 6:
			SE.setBuffer(SE_6);
			break;
		case 7:
			SE.setBuffer(SE_7);
			break;
		default:
			break;
		}
		CheckSEnum = SENumber;
	}
}

void SoundManager::StartSE(int SEVolume, bool IsPlaySE) {
	if ((SE.getStatus() != sf::Music::Playing || IsPlaySE ) && !StopSE)
	{
		SE.setVolume(SEVolume);
		SE.play();
		IsPlaySE = false;
		if (CheckSEnum == 4)StopSE = true;
	}
}