#include<System/MakeStageSystem.hpp>
#include<Entity/Enemy1Class.hpp>
#include<System/Gamecontext.hpp>


void Stage::FirstLoad(int roomID, json SummonEnemyData, json Stagedata) {
    if (roomID == 0) {
        CurrentRoom.loadRoom(Stagedata,SummonEnemyData, roomID);
    }
}


void Stage::load(int roomID, json SummonEnemyData, json stagedata) {
        CurrentRoom.loadRoom(stagedata,SummonEnemyData,roomID);
}

void Stage::Drawstage(Gamesystem*sys) {
    sys->canvas.draw(BackgroundSp);
    for (int y = 0; y < CurrentRoom.Height; y++) {
        for (int x = 0; x < CurrentRoom.Width; x++) {
            switch (CurrentRoom.tiles[(y * CurrentRoom.Width) + x]) {
                //0->–³@1->’n–Ê@2->ž™
            case 1:
                Floorsp[0].setPosition(x * 16, y * 16);
                sys->canvas.draw(Floorsp[0]);
                break;
            case 2:
                Floorsp[1].setPosition(x * 16, y * 16);
                sys->canvas.draw(Floorsp[1]);
            }
        }
    }
}