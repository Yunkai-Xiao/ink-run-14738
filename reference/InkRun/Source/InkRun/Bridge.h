#pragma once

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"
#include "GameFramework/HUD.h"
#include "ImageUtils.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"
#include "CanvasItem.h"
#include "Fonts/CompositeFont.h"
#include "Fonts/SlateFontInfo.h"

namespace Redshift {
using Sheets = TArray<TObjectPtr<UTexture2D>>;
inline bool Load(Sheets& art)
{
    if (!art.Num()) {
        for (auto* n : {TEXT("Bed"),TEXT("Cab"),TEXT("Roller"),TEXT("Rush"),TEXT("Fork"),TEXT("Chip"),TEXT("Master"),TEXT("Crate"),TEXT("Cyan"),TEXT("Amber"),TEXT("Red"),TEXT("Register")}) {
            FString path=FPaths::ProjectContentDir()/TEXT("Print")/(FString(n)+TEXT(".png"));
            auto* page=FImageUtils::ImportFileAsTexture2D(path);
            if (page) {
                page->Filter=TF_Bilinear;
                page->AddressX=TA_Clamp;
                page->AddressY=TA_Clamp;
                page->UpdateResource();
            } else UE_LOG(LogTemp,Error,TEXT("Missing print %s"),n);
            art.Add(page);
        }
    }
    for (const auto& p : art) if (!p) return false;
    return true;
}
struct Box {
    float x,y,w,h;
    bool Has(float a,float b) const { return a>=x && a<x+w && b>=y && b<y+h; }
    float MidX() const { return x+w*.5f; }
    float MidY() const { return y+h*.5f; }
};
inline TSharedPtr<const FCompositeFont> Typeface()
{
    return MakeShared<FCompositeFont>(FName(TEXT("Ember")),
        FPaths::EngineContentDir()/TEXT("Slate/Fonts/DroidSansFallback.ttf"),
        EFontHinting::Auto, EFontLoadingPolicy::LazyLoad);
}
inline constexpr int Ink=0x0c1723, Navy=0x142434, Bone=0xffefd2, Gold=0xffcd69,
    Honey=0xeead4c, Gray=0xa6c0c6, Teal=0x6fe9c5, Red=0xff8d78, Brass=0xc38b52, Sea=0x164244, Shade=0x273b4c;
inline FLinearColor Paint(int rgb,float a=1.f) {
    auto c=FLinearColor::FromSRGBColor(FColor((rgb>>16)&255,(rgb>>8)&255,rgb&255));
    c.A=a; return c;
}
struct Press {
    AHUD& Hud;
    UCanvas* Stage;
    Sheets& Art;
    TSharedPtr<const FCompositeFont> Font;
    float S,L,U;
    float MX=-1,MY=-1;
    Press(AHUD& h,UCanvas* c,Sheets& art,const TSharedPtr<const FCompositeFont>& font)
        : Hud(h),Stage(c),Art(art),Font(font) {
        S=FMath::Min(c->SizeX/1280.f,c->SizeY/720.f);
        L=(c->SizeX-1280*S)/2;
        U=(c->SizeY-720*S)/2;
    }
    void Mouse(float px,float py) { MX=(px-L)/S; MY=(py-U)/S; }
    void B(float x,float y,float w,float h,int rgb,float opacity=1) {
        if (w>0 && h>0) Hud.DrawRect(Paint(rgb,opacity),L+x*S,U+y*S,S*w,S*h);
    }
    void Pic(int id,float x,float y,float w,float h,float alpha=1,float degrees=0,
             float u=0,float v=0,float du=1,float dv=1,int tint=0xffffff) {
        Hud.DrawTexture(Art[id],L+x*S,U+y*S,w*S,h*S,u,v,du,dv,Paint(tint,alpha),
            BLEND_Translucent,1,false,degrees,FVector2D(.5,.5));
    }

    // Anchor text at its vertical midpoint. A narrow repeat pass adds weight to display letters.
    void T(const FString& str,float x,float y,int size,int color=Bone,bool centre=true,bool heavy=false) {
        if (str.IsEmpty()) return;
        const FSlateFontInfo info(Font,FMath::Max(6.f,FMath::RoundToFloat(size*S*.75f)));
        FCanvasTextItem t(FVector2D(FMath::RoundToFloat(L+x*S),FMath::RoundToFloat(U+y*S)),
                          FText::FromString(str),info,Paint(color));
        // Canvas checks a UFont even when glyphs come from the per-item composite face.
        t.Font=UEngine::GetSmallFont();
        t.bCentreX=centre; t.bCentreY=true;
        Stage->DrawItem(t);
        if (heavy) {
            t.Position.X+=FMath::Max(1.f,FMath::RoundToFloat(S*size*.027f));
            Stage->DrawItem(t);
        }
    }
    void Edge(Box a,int bg,int rim=Brass) {
        const auto [x,y,w,h]=a;
        B(x+6,y,w-12,h,rim);B(x,y+6,w,h-12,rim);
        B(x+2,y+3,w-4,h-6,rim);
        B(x+6,y+2,w-12,h-4,bg);B(x+2,y+6,w-4,h-12,bg);
        B(x+4,y+4,w-8,h-8,bg);B(x+7,y+3,w-14,2,Bone,.091f);
    }
    void Fill(float x,float y,float w,int val,int total,int col) {
        B(x,y,w,10,Ink); B(x+2,y+2,(w-4)*FMath::Clamp(float(val)/total,0.f,1.f),6,col);
        for(int i=1;i<total;i++) if(i%(total<=23?3:5)==0) B(x+w*i/total,y,2,10,Ink,.71f);
    }
};
}
