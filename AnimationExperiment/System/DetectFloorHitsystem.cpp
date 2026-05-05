#include<System/DetectFloorHitsystem.hpp>
#include<Stage/Room.hpp>

bool IsHitFloor(sf::Vector2f Position, sf::Vector2f Hitsize, Room& room) {
	float Bottom = Position.y - 1.0f;
	int PlayerJudgeFloorLeft = ((int(Bottom / 16) * room.Width) + int((Position.x - Hitsize.x)/ 16));
	int PlayerJudgeFloorRight = ((int(Bottom / 16) * room.Width) + int((Position.x + Hitsize.x) / 16));
	if (room.tiles[PlayerJudgeFloorLeft] == 1 || room.tiles[PlayerJudgeFloorRight] == 1)
		return true;
	else
		return false;
}

bool IsHitRoof(sf::Vector2f Position, sf::Vector2f Hitsize, Room& room) {
	float Top = Position.y - Hitsize.y;
	int PlayerJudgeRoofLeft = ((int(Top / 16) * room.Width) + int((Position.x - Hitsize.x) / 16));
	int PlayerJudgeRoofRight = ((int(Top / 16) * room.Width) + int((Position.x + Hitsize.x) / 16));
	if (room.tiles[PlayerJudgeRoofLeft] == 1 || room.tiles[PlayerJudgeRoofRight] == 1)
		return true;
	else
		return false;
}

bool IsHitWallLeft(sf::Vector2f Position, sf::Vector2f Hitsize, Room& room) {
	float Top = Position.y - Hitsize.y;
	float Bottom = Position.y - 2.0f;

	int PlayerJudgeWallLeft1 = ((int(Top / 16) * room.Width) + int((Position.x - Hitsize.x) / 16));
	int PlayerJudgeWallLeft2 = ((int((Top + Bottom) / 2 / 16) * room.Width) + int((Position.x - Hitsize.x) / 16));
	int PlayerJudgeWallLeft3 = ((int(Bottom / 16) * room.Width) + int((Position.x - Hitsize.x) / 16));
	if (room.tiles[PlayerJudgeWallLeft1] == 1 || room.tiles[PlayerJudgeWallLeft2] == 1 || room.tiles[PlayerJudgeWallLeft3] == 1)
		return true;
	else
		return false;
}

bool IsHitWallRight(sf::Vector2f Position, sf::Vector2f Hitsize, Room& room) {
	float Top = Position.y - Hitsize.y;
	float Bottom = Position.y - 2.0f;
	int PlayerJudgeWallRight1 = ((int(Top / 16) * room.Width) + int((Position.x + Hitsize.x) / 16));
	int PlayerJudgeWallRight2 = ((int((Top + Bottom) / 2 / 16) * room.Width) + int((Position.x + Hitsize.x) / 16));
	int PlayerJudgeWallRight3 = ((int(Bottom / 16) * room.Width) + int((Position.x + Hitsize.x) / 16));
	if (room.tiles[PlayerJudgeWallRight1] == 1 || room.tiles[PlayerJudgeWallRight2] == 1 || room.tiles[PlayerJudgeWallRight3] == 1)
		return true;
	else
		return false;
}
HitInfo CalcHit(sf::Vector2f position, sf::Vector2f Hitsize, Room& room) {
	HitInfo hit{};

	hit.floor = IsHitFloor(position, Hitsize,room);
	hit.roof = IsHitRoof(position, Hitsize, room);
	hit.wallLeft = IsHitWallLeft(position, Hitsize, room);
	hit.wallRight = IsHitWallRight(position, Hitsize, room);

	return hit;
}

void HitPositionFix(HitInfo hit, sf::Vector2f* Position, sf::Vector2f* Speed,sf::Vector2f HitSize) {
    if (hit.floor) {
        Speed->y = 0.f;
        Position->y = int((Position->y + 2) / 16) * 16;
    }
    if (hit.roof) {
        Speed->y = 0.f;
        // 天井の下端よりも少し下に移動
        int tileY = int((Position->y - HitSize.y - 1) / 16);
        Position->y = (tileY + 1) * 16 + HitSize.y + 1;
    }
    if (hit.wallLeft && Speed->x < 0) {
        Speed->x = 0.f;
        int tileX = (Position->x - HitSize.x) / 16 - 1;
        Position->x = (tileX + 1) * 16 + HitSize.x + 1;
    }
    if (hit.wallRight && Speed->x > 0) {
        Speed->x = 0.f;
        int tileX = (Position->x + HitSize.x) / 16 + 1;
        Position->x = tileX * 16 - HitSize.x - 1;
    }
}

void HitPositionFix_X(HitInfo hit, sf::Vector2f* Position, sf::Vector2f* Speed, sf::Vector2f HitSize) {
	if (hit.wallLeft && Speed->x < 0) {
		Speed->x = 0.f;
		int tileX = (Position->x - HitSize.x) / 16 /* - 1*/;
		Position->x = (tileX + 1) * 16 + HitSize.x + 0.1f;
	}
	if (hit.wallRight && Speed->x > 0) {
		Speed->x = 0.f;
		int tileX = (Position->x + HitSize.x) / 16 /* + 1*/;
		Position->x = tileX * 16 - HitSize.x - 0.1f;
	}
}

void HitPositionFix_Y(HitInfo hit, sf::Vector2f* Position, sf::Vector2f* Speed, sf::Vector2f HitSize) {
	if (hit.floor) {
		Speed->y = 0.f;
		int tileY = int(Position->y / 16);
		Position->y = tileY * 16 +1.0f;
	}
	if (hit.roof) {
		Speed->y = 0.f;
		int tileY = int((Position->y - HitSize.y) / 16);
		Position->y = (tileY + 1) * 16 + HitSize.y;
	}
}

int DetectChangeFloor(sf::Vector2f Position, sf::Vector2f HitSize, Room& room) {
	int PlayerJudgeFloorLeftTop = ((int((Position.y) / 16) * room.Width) + int((Position.x - HitSize.x) / 16));
	int PlayerJudgeFloorRightTop = ((int((Position.y) / 16) * room.Width) + int((Position.x + HitSize.x) / 16));
	int PlayerJudgeFloorLeftUnder = ((int((Position.y - 18) / 16) * room.Width) + int((Position.x - HitSize.x) / 16));
	int PlayerJudgeFloorRightUnder = ((int((Position.y - 18) / 16) * room.Width) + int((Position.x + HitSize.x) / 16));
	if (room.tiles[PlayerJudgeFloorLeftTop] == 3 || room.tiles[PlayerJudgeFloorRightTop] == 3
		|| room.tiles[PlayerJudgeFloorLeftUnder] == 3 || room.tiles[PlayerJudgeFloorRightUnder] == 3) {
		return 3;//次のエリアへ
	}
	else if (room.tiles[PlayerJudgeFloorLeftTop] == 4 || room.tiles[PlayerJudgeFloorRightTop] == 4
		|| room.tiles[PlayerJudgeFloorLeftUnder] == 4 || room.tiles[PlayerJudgeFloorRightUnder] == 4) {
		return 4;//前のエリアへ
	}
	else if (room.tiles[PlayerJudgeFloorLeftTop] == 6 || room.tiles[PlayerJudgeFloorRightTop] == 6
		|| room.tiles[PlayerJudgeFloorLeftUnder] == 6 || room.tiles[PlayerJudgeFloorRightUnder] == 6) {
		return 6;//クリア
	}
	else if (room.tiles[PlayerJudgeFloorLeftTop] == 2 || room.tiles[PlayerJudgeFloorRightTop] == 2
		|| room.tiles[PlayerJudgeFloorLeftUnder] == 2 || room.tiles[PlayerJudgeFloorRightUnder] == 2) {
		return 2;//死亡
	}

	return 0;
}