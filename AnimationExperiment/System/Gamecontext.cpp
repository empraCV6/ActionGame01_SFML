#include<System/Gamecontext.hpp>

void Gamesystem::FadeINProcess(Gamesystem* Gsystem, bool* FadeIN) {
	if (Gsystem->Fadevalue + 5 <= 255)
		Gsystem->Fadevalue += 5;
	else
	{
		Gsystem->Fadevalue = 255;
		*FadeIN =false;
	}
	Gsystem->Fade.setFillColor(sf::Color(0,0,0, Gsystem->Fadevalue));
	Gsystem->canvas.draw(Gsystem->Fade);
}

void Gamesystem::FadeOUTProcess(Gamesystem* Gsystem, bool* FadeOUT) {
	if(Gsystem->Fadevalue - 5 >= 0)
		Gsystem->Fadevalue -= 5;
	else
	{
		Gsystem->Fadevalue = 0;
		*FadeOUT = false;
	}
	Gsystem->Fade.setFillColor(sf::Color(0,0,0, Gsystem->Fadevalue));
	Gsystem->canvas.draw(Gsystem->Fade);
}