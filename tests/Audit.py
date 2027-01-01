"""Check recorded impacts and scores independently of the UE simulation."""
import csv,sys
from pathlib import Path
def require(v,msg):
    if not v:raise ValueError(msg)
def audit(p):
    marks={};score=0;hp=5;chain=0;last=-99;stage=-1;counts=[0]*4
    rows=list(csv.DictReader((p/'Hits.csv').read_text('utf8').splitlines()))
    for number,r in enumerate(rows,2):
        n,fire,t,ink,target,age,result,total,health,links=map(int,r.values())
        if n!=stage:
            require(n==stage+1,'stage order')
            stage=n;hp=5;chain=0;marks={};last=-99
            if n==1:score=0
        require(0<=fire<t and 0<health<=hp and ink in [1,2],number)
        if health<hp or t-last>65:chain=0
        hp=health
        if not target:expected=6;life=-1
        elif ink==1:marks[target]=t;expected=1;life=0
        elif target not in marks:expected=4;life=-1
        else:
            life=t-marks[target]
            expected=2 if life<4 else 3 if life>10 else 5
            if expected==5:
                del marks[target];counts[n]+=1;last=t
                chain+=1;score+=100+25*min(8,chain-1)
        require((result,age,total,links)==(expected,life,score,chain),number)
    require(counts==[1,2,4,3] and score==975 and hp==2 and len(rows)==36,'route')
    data=(p/'Walk.csv').read_text('utf8').splitlines()
    require(len(data)==17 and data[-1]=='PASS,InkRun' and all(x.endswith(',1') for x in data[1:-1]),'checkpoints')
    print('PASS: 36 contacts, 15 checkpoints, 1 practice + 9 campaign prints, score 975, hp 2')
if __name__=='__main__':audit(Path(sys.argv[1]))
