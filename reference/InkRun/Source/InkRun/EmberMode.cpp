#include "EmberMode.h"
#include "EmberHUD.h"
#include "Modules/ModuleManager.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, InkRun, "InkRun");
AEmberMode::AEmberMode(){
    DefaultPawnClass=nullptr;HUDClass=AEmberHUD::StaticClass();
}
void AEmberMode::StartPlay(){Super::StartPlay();}
