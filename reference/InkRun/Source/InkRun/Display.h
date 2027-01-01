#pragma once
#include "Bridge.h"
#include "Roll.h"
#include "InputKeyEventArgs.h"
#include "GameFramework/PlayerController.h"
#include "Misc/FileHelper.h"
namespace Redshift {
using namespace Pressroom;
struct Run {
    Game m;
    TSharedPtr<const FCompositeFont> Face=Typeface();
    bool Test=false,help=false,paused=false,slow=false,ok=true;
    int pending=0,frame=0,phase=0,checks=0;
    double carry=0;
    FString journal=TEXT("label,level,tick,health,score,best,hits,message,ok\n");
    V cursor{0,0};
    bool mouse=false;
    void Update(APlayerController* pc,Press& c,double dt){
        auto down=[&](FKey k){return pc->IsInputKeyDown(k);};
        auto key=[&](FKey k){return pc->WasInputKeyJustPressed(k);};
        if(key(EKeys::Escape)&&!Test){FPlatformMisc::RequestExit(false);return;}
        if(key(EKeys::H)){help=!help;pending=0;return;}
        if(help)return;
        if(key(EKeys::P)&&m.mode==Mode::Run){paused=!paused;pending=0;return;}
        if(paused)return;
        if(key(EKeys::T)){m.Start(0);pending=0;carry=0;return;}
        if(key(EKeys::R)&&m.mode!=Mode::Cover){
            m.Start(m.level,m.baseScore,m.priorBest);pending=0;carry=0;return;
        }
        if(key(EKeys::Enter)){
            if(m.mode==Mode::Clear)m.Start(m.level+1,m.score,m.best);
            else if(m.mode==Mode::Dead)m.Start(m.level,m.baseScore,m.priorBest);
            else if(m.mode!=Mode::Run||!m.level)m.Start(1);
            pending=0;carry=0;return;
        }
        if(m.mode!=Mode::Run)return;
        slow=down(EKeys::LeftShift);
        Input in;
        in.move={double(down(EKeys::D))-down(EKeys::A),double(down(EKeys::S))-down(EKeys::W)};
        cursor={c.MX-24.,c.MY-84.};
        if(key(EKeys::J)||key(EKeys::K)){pending=key(EKeys::J)?1:2;mouse=false;}
        if(!Test&&(key(EKeys::LeftMouseButton)||key(EKeys::RightMouseButton))){
            pending=key(EKeys::LeftMouseButton)?1:2;mouse=true;
        }
        in.aim=cursor;in.manual=mouse;
        carry+=dt*(slow?.45:1.);
        while(carry+1e-8>=Dt&&m.mode==Mode::Run){
            in.shot=pending;pending=0;m.Step(in);carry-=Dt;
        }
    }
};
constexpr int Mint=0x4df6e1,Orange=0xff9b4b,Hot=0xff566b,Cream=0xffedc7,Paper=0xe7d8b7,Shadow=0x0b1723,Plate=0x1b3442;
struct Faceplate {
    Press& c;Run& d;Game& m;
    void Field(){
        c.Pic(0,24,84,1024,548);
        for(auto w:m.walls)c.Pic(7,24+w.x,84+w.y,w.w,w.h);
        for(auto& b:m.bots){
            auto v=b.At(m.t);float x=24+v.x,y=84+v.y,r=b.radius;
            if(b.kind==Master){
                c.B(x-78,y-29,156,66,Shadow);c.B(x-75,y-26,150,56,Gray);
                for(int j=0;j<3;j++)c.B(x-65+45*j,y+18,40,9,j<b.hp?Hot:Shadow);
            }
            float dim=r*2.62f;
            c.Pic(b.kind==Dummy?2:2+b.kind,x-dim/2,y-dim/2,dim,dim,1,b.kind==Rush?0:9.f*FMath::Sin(m.t*.16f));
            int a=m.t-b.mark;
            if(b.id==m.focus&&!d.mouse){
                for(int j:{-1,1})for(int k:{-1,1}){
                    c.B(x+j*(r+12)-6,y+k*(r+13),14,2,Cream);
                    c.B(x+j*(r+13),y+k*(r+12)-6,2,13,Cream);
                }
            }
            if(a>=0&&a<=15){
                float size=(r+16)*2.45f;
                int col=a<4?Mint:a<=10?Orange:Gray;
                c.Pic(11,x-size/2,y-size/2,size,size,a<=10?1:.4f,m.t*4);
                float top=y-r-45;
                c.B(x-49,top,98,24,Shadow);
                c.T(FString::Printf(TEXT("%02d  %s"),a,a<4?TEXT("等待"):a<=10?TEXT("显色"):TEXT("过期")),x,top+12,16,col);
            }
        }
        for(auto& z:m.shots){
            float x=24+z.p.x,y=84+z.p.y;
            c.Pic(7+z.ink,x-18,y-12,36,24,1,float(std::atan2(z.v.y,z.v.x)*180/Pi));
        }
        for(auto& p:m.spots)for(int i=0;i<11;i++){
            double a=2*Pi*i/11,r=(m.t-p.tick+2)*(2+i%4);
            c.B(21+p.p.x+r*std::cos(a),81+p.p.y+r*std::sin(a),7,6,p.color==3?Hot:p.color==1?Mint:Orange,1-(m.t-p.tick)*.09f);
        }
        auto z=m.car;float x=24+z.x,y=84+z.y;
        c.Pic(1,x-41,y-41,82,82,m.guard%4<2?1:.48f,float(std::atan2(m.aim.y,m.aim.x)*180/Pi));
        for(int i=0;i<6;i++)c.B(x+m.aim.x*(48+i*12)-2,y+m.aim.y*(48+i*12)-2,4,4,Cream,.75f-i*.09f);
        if(d.mouse&&c.MX>=24&&c.MX<1048&&c.MY>=84&&c.MY<632){
            c.B(c.MX-10,c.MY,21,2,Mint);c.B(c.MX,c.MY-10,2,21,Mint);
        }
    }
    void Board(){
        c.B(-1600,-1200,4500,3600,Shadow);
        c.B(24,23,9,37,Mint);c.B(38,23,9,37,Orange);
        c.T(TEXT("双 墨 突 围"),66,40,32,Cream,false,true);
        const TCHAR* title[]={TEXT("试印台"),TEXT("巡回辊道"),TEXT("分切车间"),TEXT("终印压床")};
        c.T(FString::Printf(TEXT("0%d   /   %s"),m.level,title[m.level]),316,41,22,Mint,false,true);
        c.T(FString::Printf(TEXT("连锁  %02d"),m.chain),721,42,21,Orange);
        c.T(FString::Printf(TEXT("%06d"),m.score),961,39,36,Cream,true,true);
        c.T(TEXT("H  帮助    P  暂停"),1164,42,18,Gray);
        Field();
        c.B(1064,84,192,548,Plate);
        c.T(TEXT("车体耐久"),1160,117,18,Cream);
        for(int i=0;i<5;i++)c.B(1082+i*32,142,27,16,i<m.hp?Hot:Shadow);
        c.T(m.reload?TEXT("补墨中"):TEXT("剩余墨弹"),1160,202,18,m.reload?Orange:Cream);
        for(int i=0;i<8;i++)c.B(1082+i*20,225,15,29,i<m.ammo?Cream:Shadow);
        if(m.reload)c.B(1082,259,156.f*(23-m.reload)/23,4,Orange);
        c.B(1080,284,160,2,Gray,.35f);
        c.T(TEXT("青墨标记"),1160,316,20,Mint,true,true);
        c.T(TEXT("J  /  鼠标左键"),1160,349,17,Cream);
        c.T(TEXT("橙墨显色"),1160,409,20,Orange,true,true);
        c.T(TEXT("K  /  鼠标右键"),1160,442,17,Cream);
        c.B(1080,477,160,2,Gray,.35f);
        c.T(m.level==3?TEXT("护板已拆"):m.level?TEXT("本段击破"):TEXT("试印成功"),1160,513,17,Gray);
        c.T(FString::Printf(TEXT("%02d / %s"),m.hits,!m.level?TEXT("自由"):m.level==1?TEXT("02"):m.level==2?TEXT("04"):TEXT("03")),1160,569,28,Cream,true,true);
        c.T(TEXT("WASD  移动      Shift  慢放      R  重试"),25,674,17,Gray,false);
        const TCHAR* notes[]={TEXT(""),TEXT("已上青墨"),TEXT("过早"),TEXT("过晚"),TEXT("缺少青墨"),TEXT("显色成功"),TEXT("被掩体挡住"),TEXT("车体受损")};
        bool show=m.t<m.until&&m.message>0;
        FString note=show?FString(notes[m.message]):!m.level?TEXT("先按 J，约半秒后按 K。回车出发"):m.level==2?TEXT("从下方绕过挡板，小心分裂"):m.level==3?TEXT("从中央穿过，避开扇形弹幕"):TEXT("橙墨须在青墨命中后第 4 到 10 步到达");
        if(show&&m.age>=0&&m.message!=Blue)note+=FString::Printf(TEXT("   /   第 %d 步"),m.age);
        c.T(note,734,673,19,show&&m.message==Hurt?Hot:show&&m.message==Blue?Mint:Orange,true,true);
        c.T(d.slow?TEXT("慢放中"):d.mouse?TEXT("自由瞄准"):TEXT("自动领射"),1160,674,18,Mint);
    }
    void Draw(){
        Board();
        if(!d.help&&!d.paused&&m.mode==Mode::Run)return;
        c.B(24,84,1024,548,Shadow,.54f);
        c.B(198,155,686,417,Shadow,.6f);c.B(188,145,686,417,Paper);
        c.B(188,145,343,9,Mint);c.B(531,145,343,9,Orange);
        bool intro=m.mode==Mode::Cover||d.help;
        const TCHAR* heading=d.help?TEXT("双色印刷手册"):d.paused?TEXT("印刷暂停"):intro?TEXT("双 墨 突 围"):m.mode==Mode::Dead?TEXT("车体损毁"):m.mode==Mode::Done?TEXT("三段印刷完成"):TEXT("车间清空");
        c.T(heading,531,206,38,Shadow,true,true);
        if(intro){
            c.Pic(1,243,238,101,101);c.Pic(8,394,263,67,45);c.Pic(9,532,263,67,45);
            c.Pic(2,676,243,87,87);c.Pic(11,660,227,119,119);
            c.T(TEXT("先用青墨标记，再让橙墨在第 4 到 10 步命中同一台靶机。"),531,359,19,Shadow);
            c.T(TEXT("J 和 K 自动瞄准，鼠标左右键自由射击。橙墨飞得更快。"),531,398,18,Shadow);
            c.T(TEXT("每秒 20 步。按住 Shift 放慢节奏，绕开挡板，躲避红弹。"),531,435,18,Shadow);
        }else{
            c.T(FString::Printf(TEXT("得分  %06d      最长连锁  %02d"),m.score,m.best),531,300,27,Shadow,true,true);
            c.T(d.paused?TEXT("按 H 查阅双色印刷手册"):m.mode==Mode::Dead?TEXT("重试保留已完成车间的得分，耐久回满。"):m.mode==Mode::Done?TEXT("三组护板已全部显色，印刷车安全通过。"):TEXT("进入下一段时自动补满耐久和墨弹。"),531,385,19,Shadow);
        }
        c.B(246,471,570,58,Shadow);
        c.T(d.help?TEXT("H  返回"):d.paused?TEXT("P  继续"):intro?TEXT("回车  开始突围       T  练习时机"):m.mode==Mode::Clear?TEXT("回车  下一车间"):m.mode==Mode::Dead?TEXT("回车  重试本段"):TEXT("回车  重新开始"),531,500,22,Cream,true,true);
    }
};
}
