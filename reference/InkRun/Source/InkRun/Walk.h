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
    tap(3,EKeys::T);
    int a=4;
    tap(a,EKeys::J);tap(a+5,EKeys::K);
    if(f==a+11)snap(TEXT("02-Early"),g.t==11&&g.message==Early&&g.age==2);
    tap(a+38,EKeys::J);tap(a+48,EKeys::K);
    if(f==a+49)snap(TEXT("03-Marked"),g.t==49&&g.message==Blue);
    if(f==a+54)snap(TEXT("04-Print"),g.t==54&&g.message==Print&&g.age==7&&g.hits==1);
    tap(a+76,EKeys::J);tap(a+91,EKeys::K);
    if(f==a+97)snap(TEXT("05-Late"),g.message==Late&&g.age==12);
    tap(107,EKeys::P);
    if(f==111)snap(TEXT("06-Hold"),d.paused&&g.t==103);
    tap(114,EKeys::P);
    tap(118,EKeys::Enter);
    for(int l=1;l<=3;l++){
        int start=l==1?119:l==2?193:382;
        int off=l==1?0:l==2?52:43;
        if(l==2){
            hold(start,10,EKeys::S);hold(start+10,32,EKeys::D);hold(start+42,10,EKeys::W);
        }else if(l==3)hold(start,43,EKeys::D);
        for(int j=0;j<(l==1?2:l==2?4:9);j++){
            tap(start+off+35*j+1,EKeys::J);tap(start+off+35*j+(l==1?13:11),EKeys::K);
        }
    }
    if(f==119+16)snap(TEXT("07-Patrol"),g.level==1&&g.t==16&&g.bots.size()==2);
    if(f==119+65)snap(TEXT("08-Chain"),g.mode==Mode::Clear&&g.score==225&&g.best==2);
    tap(192,EKeys::Enter);
    if(f==193+52)snap(TEXT("09-Corner"),g.level==2&&g.car.x==450&&g.car.y==274);
    if(f==193+110)snap(TEXT("10-Split"),g.hits==2&&g.bots.size()==2&&g.bots[0].kind==Chip);
    if(f==193+179)snap(TEXT("11-Cut"),g.mode==Mode::Clear&&g.score==675);
    tap(381,EKeys::Enter);
    if(f==382+58)snap(TEXT("12-Wall"),g.message==Steel&&g.plates==0);
    if(f==382+100)snap(TEXT("13-Press"),g.level==3&&g.plates==1);
    if(f==382+169)snap(TEXT("14-Last"),g.plates==2&&g.reload>0);
    if(f==382+342)snap(TEXT("15-Finish"),g.mode==Mode::Done&&g.score==975&&g.hp==2&&g.plates==3);
    if(f==730){
        bool ok=d.ok&&d.checks==15;
        auto path=FPaths::ProjectSavedDir();
        FString events=TEXT("stage,fire,hit,ink,target,age,result,score,hp,chain\n");
        events+=UTF8_TO_TCHAR(g.events.c_str());
        ok&=FFileHelper::SaveStringToFile(events,*(path/TEXT("Hits.csv")),FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
        d.journal+=ok?TEXT("PASS,InkRun"):TEXT("FAIL,InkRun");
        ok&=FFileHelper::SaveStringToFile(d.journal,*(path/TEXT("Walk.csv")),FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
        FPlatformMisc::RequestExitWithStatus(false,ok?0:6);
    }
}
}
