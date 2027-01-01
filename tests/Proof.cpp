#include "../reference/InkRun/Source/InkRun/Roll.h"
#include <iostream>
using namespace Pressroom;
int main(int argc,char** argv){
    int passed=0,failed=0;
    auto test=[&](bool ok,const char* label){
        if(ok)++passed;
        else {++failed;if(failed<10)std::cout<<"FAIL "<<label<<"\n";}
    };
    const bool negative=argc==2&&std::string(argv[1])=="--negative";
    int valid=0;
    for(int a=1;a<=90;++a)for(int b=1;b<=90;++b){
        Game g;g.Start(0);auto& u=g.bots[0];
        g.t=a;g.Hit(u,{{},{},1,a});g.t=b;
        g.Hit(u,{{},{},2,b});g.Hit(u,{{},{},2,b});
        bool expected=b>=a+4&&b<=a+10;
        valid+=g.hits;test(g.hits==int(expected),"window and consumption");
    }
    test(valid==581,"accepted count");
    int reached=0;
    for(int speed=3;speed<=27;speed++)for(int x=20;x<=170;x++){
        int tick=0;
        for(int j=0;j<80;j++)if(Sweep({double(j*speed),0},{double(speed),0},{double(x+j),0},{1,0},0)<=1){tick=j+1;break;}
        int need=(x+speed-2)/(speed-1);
        test(tick==(need>80?0:need),"moving interception");
        reached+=int(tick>0);
    }
    test(reached==3765,"reach count");
    test(Sweep({0,0},{60,60},{60,0},{-60,60},1)<.5,"diagonal crossing");
    test(Sweep({0,0},{60,60},{70,0},{0,0},1)>1,"diagonal miss");
    Game g;g.Start(0);auto mark=[&](int t,int ink){g.t=t;g.Hit(g.bots[0],{{},{},ink,t});};
    mark(1,1);mark(7,1);mark(9,2);test(g.message==Early&&!g.hits,"refresh");
    mark(11,2);test(g.hits==(negative?0:1),"age four must print");
    mark(24,1);mark(34,2);test(g.hits==2,"age ten");
    g.Start(0);g.walls={{234,250,1,60}};g.Step({{},{},1});
    for(int i=0;i<12;i++)g.Step({});
    test(g.message==Steel&&g.bots[0].mark<0,"no wall penetration");
    g.Start(0);g.Add(Dummy,{421,274},0,0);
    g.shots.push_back({{385,274},{45,0},1,0});g.Step({});
    test(g.bots[0].mark<0&&g.bots[1].mark==1,"nearer overlapping collider");
    g.Start(1);g.bots.resize(1);g.bots[0].mark=0;g.t=4;
    for(int i=0;i<2;i++)g.shots.push_back({g.bots[0].At(g.t),{1,0},2,1});
    g.Step({});test(g.mode==Mode::Clear&&g.score==100&&g.hits==1,"same tick kill");
    g.Start(2);g.bots.erase(g.bots.begin());g.t=6;g.bots[0].mark=0;
    g.shots.push_back({g.bots[0].At(6),{1,0},2,1});g.Step({});
    test(g.bots.size()==2&&g.bots[0].kind==Chip&&g.bots[1].id!=g.bots[0].id,"two children");
    g.Start(3);
    for(int i=1;i<=3;i++){
        g.t+=6;g.bots[0].mark=g.t-5;
        for(int k=0;k<2;k++)g.shots.push_back({g.bots[0].At(g.t),{1,0},2,g.t});
        g.Step({});test(g.plates==i&&g.hits==i&&(i==3?g.mode==Mode::Done:g.bots[0].hp==3-i&&g.bots[0].speed==3+i*2),"boss phase");
    }
    g.Start(1,225,2);
    for(int j=0;j<2000&&g.mode==Mode::Run;++j)g.Step({});
    test(g.mode==Mode::Dead&&g.hp==0,"idle loss");
    g.Start(g.level,g.baseScore,g.priorBest);
    test(g.hp==5&&g.score==225&&g.best==2&&g.shots.empty()&&!g.t,"retry");
    g.Start(0);for(int j=0;j<15;j++)g.Step({{},{},1});
    test(g.reload==23&&!g.ammo,"empty");
    for(int j=0;j<23;j++)g.Step({});
    test(g.reload==0&&g.ammo==8,"refill");
    g.Start(1);g.Step({{0,1},{700,284},1,true});
    test(g.car.y==284&&g.aim.x==1&&g.aim.y==0,"independent move and pointer aim");
    std::cout<<"window "<<valid<<"/8100 intercepted "<<reached<<"/3775\npassed "<<passed<<" failed "<<failed<<"\n";
    return failed?2:0;
}
