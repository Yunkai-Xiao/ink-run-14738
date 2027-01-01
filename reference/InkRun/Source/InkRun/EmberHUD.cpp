#include "EmberHUD.h"
#include "Walk.h"
#include "Engine/World.h"
void AEmberHUD::DrawHUD() {
    Super::DrawHUD();
    using namespace Redshift;
    auto* pc=GetOwningPlayerController();
    if (!pc || !Canvas || !Canvas->SizeX || !Canvas->SizeY) return;
    if (!Session) {
        Session=MakeShared<Run>();
        Session->Test=FParse::Param(FCommandLine::Get(),TEXT("InkWalk"));
        Session->m.record=Session->Test;
        pc->bShowMouseCursor=!Session->Test;
        FInputModeGameAndUI input;
        input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock).SetHideCursorDuringCapture(false);
        pc->SetInputMode(input);
    }
    if (!Load(Prints)) {FPlatformMisc::RequestExitWithStatus(false,3);return;}
    auto& d=*Session;
    Press canvas(*this,Canvas,Prints,d.Face);
    float x=0,y=0;
    if (!d.Test && pc->GetMousePosition(x,y)) canvas.Mouse(x,y);
    static const bool fast=FParse::Param(FCommandLine::Get(),TEXT("InkFast"));
    d.Update(pc,canvas,d.Test?(fast?1./60.:1./20.):FMath::Min(.10f,GetWorld()->GetDeltaSeconds()));
    Faceplate{canvas,d,d.m}.Draw();
    if(d.Test)Walk(d,pc);
}
