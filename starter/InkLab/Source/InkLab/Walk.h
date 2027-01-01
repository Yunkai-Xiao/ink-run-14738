#pragma once
#include "Display.h"
namespace Redshift {
inline void Walk(Run& d,APlayerController* pc){
    auto& g=d.m;
    auto send=[&](FKey k,bool down){
        pc->InputKey(FInputKeyEventArgs(nullptr,FInputDeviceId::CreateFromInternalId(0),k,
           down?IE_Pressed:IE_Released,down?1.f:0.f,false,FPlatformTime::Cycles64()));
    };
    auto snap=[&](const TCHAR* label,bool ok){
        d.ok&=ok;d.checks++;
        d.journal+=FString::Printf(TEXT("%s,%d,%d,%d,%d,%d,%d,%d,%d\n"),label,g.level,g.t,g.hp,g.score,g.best,g.hits,g.message,int(ok));
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(FString(label)+TEXT(".png"))),false,false);
    };
    bool fast=FParse::Param(FCommandLine::Get(),TEXT("InkFast"));
    int mult=fast?3:1;
    int raw=d.frame++-12;
    if(raw<0||raw%mult)return;
    int f=raw/mult;
    auto tap=[&](int when,FKey k){if(f==when||f==when+1)send(k,f==when);};
    auto hold=[&](int when,int count,FKey k){if(f==when||f==when+count)send(k,f==when);};
    if(f==1)snap(TEXT("01-Title"),g.mode==Mode::Cover);
    tap(3,EKeys::Enter);
    hold(4,6,EKeys::D);
    tap(10,EKeys::J);
    if(f==13)snap(TEXT("02-Launch"),g.car.x==190&&g.shots.size()==1&&g.t==9);
    if(f==20){
        bool ok=d.ok&&d.checks==2;
        d.journal+=ok?TEXT("PASS,InkLab"):TEXT("FAIL,InkLab");
        ok&=FFileHelper::SaveStringToFile(d.journal,*(FPaths::ProjectSavedDir()/TEXT("Walk.csv")),FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
        FPlatformMisc::RequestExitWithStatus(false,ok?0:6);
    }
}
}
