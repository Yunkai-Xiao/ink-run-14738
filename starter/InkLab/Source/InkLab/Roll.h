#pragma once
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include <sstream>
namespace Pressroom {
constexpr double Pi=3.141592653589793,Dt=.05;
struct V{
    double x=0,y=0;
    V operator+(V b)const{return {x+b.x,y+b.y};}
    V operator-(V b)const{return {x-b.x,y-b.y};}
    V operator*(double k)const{return {x*k,y*k};}
    double Dot(V b)const{return x*b.x+y*b.y;}
    double Len()const{return std::sqrt(Dot(*this));}
    V Unit()const{return Len()<.0001?V{1,0}:*this*(1/Len());}
};
struct Wall{double x,y,w,h;};
inline double Block(V p,V v,Wall b,double r){
    double lo=0,hi=1;
    auto slab=[&](double a,double d,double m,double n){
        if(std::abs(d)<1e-8)return a>=m-r&&a<=n+r;
        double u=(m-r-a)/d,k=(n+r-a)/d;
        lo=std::max(lo,std::min(u,k));hi=std::min(hi,std::max(u,k));return lo<=hi;
    };
    return slab(p.x,v.x,b.x,b.x+b.w)&&slab(p.y,v.y,b.y,b.y+b.h)?lo:2.;
}
enum class Mode{Cover,Run,Clear,Dead,Done};
enum Kind{Roller,Rush,Fork,Chip,Master,Dummy};
enum Result{Quiet,Blue,Early,Late,Bare,Print,Steel,Hurt,Empty};
struct Unit {
    int id,kind,hp;
    V base;
    double span,speed,radius;
    int born,mark=-1000;double phase=0;
    V At(int tick)const{
        double d=phase+(tick-born)*speed;
        if(kind==Rush)d=std::floor((tick-born)/32.)*96+std::min((tick-born)%32,8)*12;
        return base+V{0,span==0?0:span-std::abs(std::fmod(d+span,4*span)-2*span)};
    }
};
struct Ball{V p,v;int ink,sent;bool gone=false;};
struct Spot{V p;int tick,color;};
struct Input{V move,aim;int shot=0;bool manual=false;};
struct Game {
    Mode mode=Mode::Cover;
    V car{130,274},aim{1,0};
    int level=1,t=0,hp=5,score=0,baseScore=0,chain=0,best=0,priorBest=0,last=-400;
    int ammo=8,cool=0,reload=0,guard=0,serial=0,hits=0,focus=0,plates=0;
    int message=0,until=0,age=-1;
    std::vector<Wall> walls;
    std::vector<Unit> bots;
    std::vector<Ball> shots;
    std::vector<Spot> spots;
    std::string events;
    bool record=false;
    void Add(int k,V p,double span,double speed){
        bots.push_back({++serial,k,k==Master?3:1,p,span,speed,k==Master?46.:k==Chip?18.:26.,t});
    }
    void Start(int n,int points=0,int peak=0){
        bool logging=record;auto lines=std::move(events);*this=Game();record=logging;events=std::move(lines);
        level=n;mode=Mode::Run;score=baseScore=points;best=priorBest=peak;
        if(n==0){Add(Dummy,{430,274},0,0);return;}
        if(n==1){
            walls={{352,52,76,114},{560,387,76,114}};
            Add(Roller,{466,274},82,2);Add(Roller,{858,265},152,3);
        }else if(n==2){
            walls={{320,141,76,163},{605,347,76,136}};
            Add(Rush,{525,253},144,12);Add(Fork,{855,265},98,3);
        }else{
            walls={{365,65,76,148},{365,341,76,148},{650,160,64,84},{650,310,64,84}};
            Add(Master,{892,274},154,3);
        }
    }
    double Barrier(V p,V v,double radius)const{
        double a=2;for(auto b:walls)a=std::min(a,Block(p,v,b,radius));return a;
    }
    V Lead(const Unit& b,int ink)const{
        double speed=ink==1?30:45;
        for(int k=1;k<55;k++){
            V a=b.At(t+k)-car;
            if(a.Len()<=k*speed+b.radius+5)return a;
        }
        return b.At(t)-car;
    }
    int Target(int ink)const{
        double bestKey=1e9;int idx=-1;
        for(int i=0;i<int(bots.size());++i){
            auto& b=bots[i];if(!b.hp)continue;
            V ray=Lead(b,ink);
            double key=ray.Len()+(Barrier(car,ray,5)<=1?4000:0)-(ink==2&&t-b.mark<=10?2000:0);
            if(key<bestKey){idx=i;bestKey=key;}
        }
        return idx;
    }
    void Say(int m,int a=-1){message=m;age=a;until=t+19;}
    void Record(const Ball& z,int id,int a,int m){
        if(!record)return;
        std::ostringstream s;s<<level<<','<<z.sent<<','<<t<<','<<z.ink<<','<<id<<','<<a<<','<<m<<','<<score<<','<<hp<<','<<chain<<'\n';
        events+=s.str();
    }
    // TODO Resolve marks, chain scoring and armour at the contact tick.
    void Hit(Unit&,const Ball&){ }
    void Wound(){
        if(!guard){--hp;guard=22;chain=0;Say(Hurt);spots.push_back({car,t,3});}
    }
    void Step(Input in){
        if(mode!=Mode::Run)return;
        if(guard)--guard;
        if(cool)--cool;
        if(reload&&!--reload)ammo=8;
        if(t-last>65)chain=0;
        V before=car,v=in.move;
        if(v.Len()>.01&&level){
            v=v.Unit()*10;
            if(Barrier(car,{v.x,0},21)>1)car.x=std::clamp(car.x+v.x,23.,1001.);
            if(Barrier(car,{0,v.y},21)>1)car.y=std::clamp(car.y+v.y,23.,525.);
        }
        int ink=in.shot?in.shot:1;
        int lock=Target(ink);focus=lock<0?0:bots[lock].id;
        if(in.manual)aim=(in.aim-car).Unit();
        else if(lock>=0)aim=Lead(bots[lock],ink).Unit();
        if(in.shot&&!cool&&!reload){
            shots.push_back({car,aim*(ink==1?30.:45.),ink,t});cool=2;
            if(!--ammo)reload=23;
        }
        ++t;
        // TODO Add enemy volleys, relative motion sweeps, splitting and stage transitions.
        for(auto& z:shots){
            z.p=z.p+z.v;
            z.gone=z.p.x<0||z.p.x>1024||z.p.y<0||z.p.y>548;
        }
        std::erase_if(shots,[](auto& z){return z.gone;});
    }
};
}
