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
inline double Sweep(V p,V v,V centre,V travel,double r){
    V u=p-centre,d=v-travel;
    double a=d.Dot(d),b=u.Dot(d),c=u.Dot(u)-r*r;
    if(c<=0)return 0;
    double det=b*b-a*c;
    if(a<=1e-12||b>=0||det<0)return 2;
    double hit=c/(-b+std::sqrt(det));
    return hit<=1?hit:2;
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
    void Hit(Unit& u,const Ball& z){
        if(!u.hp)return;
        int a=t-u.mark;
        if(z.ink==1){u.mark=t;Say(Blue,0);}
        else if(u.mark<0)Say(Bare);
        else if(a<4)Say(Early,a);
        else if(a>10)Say(Late,a);
        else{
            u.mark=-1000;--u.hp;++hits;chain=t-last<=65?chain+1:1;best=std::max(best,chain);
            last=t;score+=100+25*std::min(8,chain-1);Say(Print,a);
            if(u.kind==Master){++plates;u.phase+=(t-u.born)*u.speed;u.speed+=2;u.born=t;}
            if(!level)u.hp=1;
        }
        Record(z,u.id,z.ink==1?0:a>999?-1:a,message);
    }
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
        int wave=level==1?62:level==2?46:38-plates*6;
        for(auto& u:bots)if(u.hp&&level){
            V at=u.At(t);
            if((at-car).Len()<u.radius+21)Wound();
            if((t+u.id*11)%wave==0){
                auto d=(car-at).Unit();
                int side=u.kind==Master?1:0;
                for(int j=-side;j<=side;++j)shots.push_back({at,(d+V{-d.y,d.x}*(j*.28)).Unit()*(level+7.),3,t});
            }
        }
        for(auto& z:shots){
            double h=Barrier(z.p,z.v,5);int idx=-1;
            if(z.ink==3){
                double f=Sweep(z.p,z.v,before,car-before,26);
                if(f<h){h=f;Wound();}
            }else for(int i=0;i<int(bots.size());i++){
                auto& b=bots[i];if(!b.hp)continue;
                V old=b.At(t-1);
                double f=Sweep(z.p,z.v,old,b.At(t)-old,b.radius+5);
                if(f<h){idx=i;h=f;}
            }
            if(h<=1){
                z.gone=true;spots.push_back({z.p+z.v*h,t,z.ink});
                if(idx>=0)Hit(bots[idx],z);
                else if(z.ink!=3){Say(Steel);Record(z,0,-1,Steel);}
            }else{
                z.p=z.p+z.v;
                if(z.p.x<0||z.p.y<0||z.p.x>1024||z.p.y>548)z.gone=true;
            }
        }
        std::vector<V> births;
        for(auto& b:bots)if(!b.hp&&b.kind==Fork)births.push_back(b.At(t));
        std::erase_if(bots,[](auto& b){return !b.hp;});
        for(auto p:births)for(int side:{-1,1})Add(Chip,p+V{side*58.,side*47.},76,4);
        std::erase_if(shots,[](auto& z){return z.gone;});
        std::erase_if(spots,[&](auto& s){return t-s.tick>=10;});
        if(hp<=0)mode=Mode::Dead;
        else if(bots.empty())mode=level==3?Mode::Done:Mode::Clear;
    }
};
}
