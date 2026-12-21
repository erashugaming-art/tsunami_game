#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/ScaleBox.h"
#include "Components/SizeBox.h"
#include "Components/SafeZone.h"
#include "Components/PostProcessComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Fonts/CompositeFont.h"
#include "Misc/Paths.h"
namespace {
struct LayerData {
 int page,id,x,y,w,h,pt,font,align,r,g,b,a;
 const TCHAR *asset,*word;
};
#include "Layers.inl"
const int invIds[]={10,13,16,19,21,23,25,27};
const int hudIds[]={46,49,52,55,57,59,61,63};
int action13(int page,int id){
 switch(page){
 case 1:if(id>=7&&id%2)return (id-7)/2;break;
 case 3:if(id==37)return 6;for(int i=0;i<8;i++)if(invIds[i]==id)return 20+i;break;
 case 4:if(id==39)return 6;break;
 case 5:
 if(id>=7&&id<=13&&id%2)return 40+(id-7)/2;
 if(id==37)return 60;
 if(id==39)return 61;
 if(id==41)return 6;
 if(id==17)return 200;
 if(id==22)return 201;
 if(id==27||id==30||id==33||id==36)return 202+(id-27)/3;
 break;
 case 6:if(id==8)return 85;if(id==13)return 86;if(id==17)return 6;break;
 case 7:if(id==8)return 1;if(id==10)return 7;if(id==12)return 8;break;
 }
 return -1;
}
int option13(int tab,int row){
 static const int map[][6]={{0,2,4,7,17,18},{9,-1,-1,-1,-1,-1},{10,14,11,12,15,16},{19,-1,-1,-1,-1,-1}};
 return map[tab][row];
}
FString eng13(int page,int id,const TCHAR* word){
 static const TMap<int,FString> trans={
 {108,TEXT("New Game")},{110,TEXT("Continue")},{112,TEXT("Settings")},{114,TEXT("How to Play")},{116,TEXT("Credits")},{118,TEXT("Quit")},
 {205,TEXT("Objectives")},{219,TEXT("TIME LEFT")},{226,TEXT("Water Level")},
 {304,TEXT("Inventory")},{308,TEXT("8 ITEM SLOTS")},{338,TEXT("Close")},
 {404,TEXT("How to Play")},{416,TEXT("Move")},{419,TEXT("Look")},{423,TEXT("Interact / Door / Valve")},{427,TEXT("Inventory")},{431,TEXT("Water Level")},{435,TEXT("Escape Routes")},{437,TEXT("Press E to interact with doors,")},{438,TEXT("valves and mission items.")},{440,TEXT("Back")},
 {504,TEXT("Settings")},{508,TEXT("Display")},{510,TEXT("Audio")},{512,TEXT("Controls")},{514,TEXT("Language")},{538,TEXT("Apply")},{540,TEXT("Defaults")},{542,TEXT("Back")},
 {604,TEXT("Escape Routes")},{609,TEXT("GROUND")},{610,TEXT("Shelter Route")},{614,TEXT("FLOOR 12")},{615,TEXT("Helicopter Route")},{616,TEXT("Which route will you take?")},{618,TEXT("Back")},
 {704,TEXT("GAME OVER")},{709,TEXT("Last Save")},{711,TEXT("Restart")},{713,TEXT("Main Menu")}};
 if(auto* v=trans.Find(page*100+id))return *v;
 return word;
}
}
void UTideAction::ActivateTide(){if(OwnerFlow.IsValid()&&Code!=1)OwnerFlow->Command(Code);}
void UTideAction::EnterTide(){
 if(!OwnerFlow.IsValid())return;
 auto& f=*OwnerFlow.Get();f.Hov=Code;f.Glow=f.Now;f.Sound(0,.09f,1.16f);
 for(int i=0;i<f.Hits.Num();++i)if(f.Hits[i].Id==Code)f.Focus=i;
}
void UTideAction::LeaveTide(){if(OwnerFlow.IsValid()&&OwnerFlow->Hov==Code)OwnerFlow->Hov=-1;}
UTexture2D* UTideScreen::Texture(const FString& Key){
 if(Key.IsEmpty())return nullptr;
 auto& tex=Flow->Kit.FindOrAdd(Key);
 if(!tex)tex=LoadObject<UTexture2D>(nullptr,*(TEXT("/Game/UI/Textures/")+Key+TEXT(".")+Key));
 return tex.Get();
}
void UTideScreen::VisibleLayer(int Id,bool bOn){
 if(auto* w=Layers.FindRef(Id).Get()){
 auto vis=bOn?(w->IsA<UButton>()?ESlateVisibility::Visible:ESlateVisibility::HitTestInvisible):ESlateVisibility::Collapsed;
 if(w->GetVisibility()!=vis)w->SetVisibility(vis);}
}
void UTideScreen::Label(int Id,const FString& Value){
 auto* t=Cast<UTextBlock>(Layers.FindRef(Id).Get());
 if(!t)return;
 if(Captions.Contains(Id)&&Captions[Id]==Value)return;
 Captions.Add(Id,Value);t->SetText(FText::FromString(Value));
 auto* s=Cast<UCanvasPanelSlot>(t->Slot);
 if(!s)return;
 auto m=FSlateApplication::Get().GetRenderer()->GetFontMeasureService()->Measure(Value,t->GetFont());
 float scale=FMath::Min(1.f,float((s->GetSize().X+3)/FMath::Max(1.,double(m.X))));
 t->SetRenderScale(V(scale,scale));
}
void UTideScreen::ImageAt(int Id,const TCHAR* Tex){
 auto* I=Cast<UImage>(Layers.FindRef(Id).Get());if(!I)return;
 VisibleLayer(Id,Tex!=nullptr);
 if(Tex){auto* T=Texture(Tex);if(T&&I->GetBrush().GetResourceObject()!=T)I->SetBrushFromTexture(T,false);}
}
void UTideScreen::StyleAt(int Id,const TCHAR* Normal,const TCHAR* Selected,bool bSelected){
 auto* Btn=Cast<UTideAction>(Layers.FindRef(Id).Get());if(!Btn)return;
 int mode=bSelected?1:0;
 if(States.Contains(Id)&&States[Id]==mode)return;
 States.Add(Id,mode);
 auto brush=[&](const TCHAR* Name,float op){
 FSlateBrush br;br.DrawAs=ESlateBrushDrawType::Image;br.SetResourceObject(Texture(Name));br.TintColor=FSlateColor(fade(C::White,op));return br;};
 FButtonStyle style;
 style.SetNormal(brush(bSelected?Selected:Normal,1)).SetHovered(brush(Id>=27&&KitPage==5&&!bSelected?Normal:Selected,.96f)).SetPressed(brush(Selected,.69f)).SetDisabled(brush(Normal,.48f));
 Btn->SetStyle(style);
}
#include "KitLayout.inl"
#include "KitSync.inl"