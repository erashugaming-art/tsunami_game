#include "TideScreen.h"
#include "Modules/ModuleManager.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "Engine/GameViewportClient.h"
#include "EngineUtils.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerInput.h"
#include "GameFramework/HUD.h"
#include "GameFramework/GameUserSettings.h"
#include "Components/InputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Sound/SoundMix.h"
#include "Sound/SoundClass.h"
#include "GameFramework/Pawn.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"
#include "Fonts/FontMeasure.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/ConfigCacheIni.h"
#include "UObject/UnrealType.h"

IMPLEMENT_MODULE(FDefaultModuleImpl,TideUI)
namespace {
using V=FVector2D;
using C=FLinearColor;
using S=FString;
using UG=UGameplayStatics;
C color(const TCHAR* hex,float alpha=1){auto c=C::FromSRGBColor(FColor::FromHex(hex));c.A=alpha;return c;}
const C Red=color(TEXT("E52D35")),Hot=color(TEXT("FF4545")),Blue=color(TEXT("32BCEB")),Gold=color(TEXT("EAB75C")),Snow=color(TEXT("F0F3F5")),Gray=color(TEXT("8996A3")),Ink=color(TEXT("080D12")),Plate=color(TEXT("111A22"));
C fade(C c,float a){c.A*=FMath::Clamp(a,0.f,1.f);return c;}
FProperty* field(UObject* o,const TCHAR* k){return IsValid(o)?o->GetClass()->FindPropertyByName(FName(k)):nullptr;}
double num(UObject* o,const TCHAR* k,double fallback=0){
 auto* f=field(o,k);
 if(auto* v=CastField<FBoolProperty>(f))return v->GetPropertyValue_InContainer(o);
 if(auto* v=CastField<FNumericProperty>(f)){
 auto* p=v->ContainerPtrToValuePtr<void>(o);
 return v->IsFloatingPoint()?v->GetFloatingPointPropertyValue(p):double(v->GetSignedIntPropertyValue(p));}
 return fallback;
}
void put(UObject* o,const TCHAR* k,int n){
 auto* f=field(o,k);
 if(auto* v=CastField<FBoolProperty>(f))v->SetPropertyValue_InContainer(o,n!=0);
 if(auto* v=CastField<FIntProperty>(f))v->SetPropertyValue_InContainer(o,n);
}
S str(UObject* o,const TCHAR* k){
 auto* f=field(o,k);
 if(auto* v=CastField<FStrProperty>(f))return v->GetPropertyValue_InContainer(o);
 if(auto* v=CastField<FTextProperty>(f))return v->GetPropertyValue_InContainer(o).ToString();
 return {};
}
void invoke(UObject* o,const TCHAR* k){if(o)if(auto*f=o->FindFunction(FName(k));f&&f->NumParms==0)o->ProcessEvent(f,nullptr);}
S clock12(int t){t=FMath::Max(t,0);return S::Printf(TEXT("%02d:%02d"),t/60,t%60);}
S val(int n){return S::FromInt(n);}
const TCHAR* cfg=TEXT("TideUI");
const TCHAR* missions[]={TEXT("GazGorevi"),TEXT("KapininArkasindakiSes"),TEXT("MO_Gorev"),TEXT("KaranliktaKalanlar"),TEXT("Cikmaz"),TEXT("SonNefes")};
const TCHAR* labels[]={TEXT("Doğalgaz kaçağı"),TEXT("Kapının arkasındaki ses"),TEXT("Yöneticinin sırrı"),TEXT("Karanlıkta kalanlar"),TEXT("Çıkmaz"),TEXT("Son nefes")};
const TCHAR* items[]={TEXT("Boş yuva"),TEXT("El feneri"),TEXT("Sığınak anahtarı"),TEXT("Teras anahtarı"),TEXT("Görevli notu"),TEXT("İlk yardım çantası")};
const TCHAR* details[]={TEXT(""),TEXT("Karanlık alanları aydınlatır."),TEXT("0. kattaki sığınak kapısını açar."),TEXT("12. katta terasa erişim sağlar."),TEXT("Görevlinin bıraktığı ipucu."),TEXT("Yaralandığında can yeniler.")};
int type12(int n){return n>0?5:FMath::Clamp(-n,0,4);}
const int limits[]={4,3,5,5,2,5,5,2,9,11,9,2,2,3,3,2,2,2,2,2};
const int starts[]={0,1,3,0,1,3,3,0,4,8,4,0,1,1,1,0,1,1,0,0};
const int rows[]={0,9,10,12,17};
const TCHAR* settings[]={TEXT("Çözünürlük"),TEXT("Ekran modu"),TEXT("Grafik kalitesi"),TEXT("FPS sınırı"),TEXT("V-Sync"),TEXT("Gölge"),TEXT("Yansıma"),TEXT("Hareket bulanıklığı"),TEXT("Parlaklık"),TEXT("Ana ses"),TEXT("Fare hassasiyeti"),TEXT("Ters dikey eksen"),TEXT("Altyazılar"),TEXT("Altyazı boyutu"),TEXT("HUD ölçeği"),TEXT("Flaşları azalt"),TEXT("Ekran efektleri")};
const FIntPoint res[]={{1280,720},{1600,900},{1920,1080},{2560,1440}};
const int caps[]={0,30,60,90,120};
S desc(int i,int n){
 if(i==0)return val(res[n].X)+TEXT(" × ")+val(res[n].Y);
 if(i==1){const TCHAR* a[]={TEXT("Tam ekran"),TEXT("Kenarlıksız"),TEXT("Pencere")};return a[n];}
 if(i==2||i==5||i==6){const TCHAR* a[]={TEXT("Düşük"),TEXT("Orta"),TEXT("Yüksek"),TEXT("Epik"),TEXT("Sinematik")};return a[n];}
 if(i==3)return n?val(caps[n]):S(TEXT("Sınırsız"));
 if(i==9)return val(n*10)+TEXT("%");
 if(i==13||i==14)return val(90+n*10)+TEXT("%");
 if(limits[i]==2)return n?TEXT("Açık"):TEXT("Kapalı");
 return val(n+1)+TEXT(" / 9");
}
}
#include "KitRoot.inl"
UTideFlow* UTideFlow::FindFlow(UObject* Context){return Context&&Context->GetWorld()?Context->GetWorld()->GetSubsystem<UTideFlow>():nullptr;}
AActor* UTideFlow::Actor(const FString& Name)const{auto* P=Actors.Find(Name);return P?P->Get():nullptr;}
void UTideFlow::OnWorldBeginPlay(UWorld& World){
 Super::OnWorldBeginPlay(World);
 if(!World.IsGameWorld()||World.GetNetMode()==NM_DedicatedServer||!World.GetMapName().EndsWith(TEXT("L_Moda12")))return;
 Handle=FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this,&UTideFlow::Pulse),.04f);
}
void UTideFlow::Deinitialize(){
 FTSTicker::GetCoreTicker().RemoveTicker(Handle);
 if(Screen)Screen->RemoveFromParent();
 if(Keys&&GetWorld()&&GetWorld()->GetFirstPlayerController())GetWorld()->GetFirstPlayerController()->PopInputComponent(Keys);
 Super::Deinitialize();
}
void UTideFlow::Sound(int I,float Volume,float Pitch){
 if(Sounds.IsValidIndex(I)&&Sounds[I])UG::PlaySound2D(GetWorld(),Sounds[I],Volume,Pitch,0,nullptr,nullptr,true);
}
void UTideFlow::Configure(bool Save){
 auto* Pc=GetWorld()->GetFirstPlayerController();
 auto* G=GEngine->GetGameUserSettings();
 if(!G||!Pc)return;
 if(!Save){
 Opt.Append(starts,20);
 for(int i=0;i<4;i++)if(G->GetScreenResolution()==res[i])Opt[0]=i;
 Opt[1]=int(G->GetFullscreenMode());Opt[2]=FMath::Clamp(G->GetOverallScalabilityLevel(),0,4);
 Opt[4]=G->IsVSyncEnabled();Opt[5]=G->GetShadowQuality();Opt[6]=G->GetReflectionQuality();
 for(int i=0;i<20;i++){int n=Opt[i];GConfig->GetInt(cfg,*val(i),n,GGameUserSettingsIni);Opt[i]=FMath::Clamp(n,0,limits[i]-1);}
 Draft=Opt;
 }else{
 if(Opt[0]!=Draft[0]||Opt[1]!=Draft[1]){G->SetScreenResolution(res[Draft[0]]);G->SetFullscreenMode(EWindowMode::Type(Draft[1]));G->ApplyResolutionSettings(false);G->ConfirmVideoMode();}
 if(Opt[2]!=Draft[2]){Draft[5]=Draft[2];Draft[6]=Draft[2];}
 Opt=Draft;
 G->SetOverallScalabilityLevel(Opt[2]);G->SetShadowQuality(Opt[5]);G->SetReflectionQuality(Opt[6]);
 G->SetVSyncEnabled(Opt[4]!=0);G->SetFrameRateLimit(caps[Opt[3]]);G->ApplyNonResolutionSettings();G->SaveSettings();
 for(int i=0;i<20;i++)GConfig->SetInt(cfg,*val(i),Opt[i],GGameUserSettingsIni);
 GConfig->Flush(false,GGameUserSettingsIni);
 }
 if(Pc->PlayerInput){
 Pc->PlayerInput->SetMouseSensitivity(.014f*(Opt[10]+1));
 if(Pc->PlayerInput->GetInvertAxisKey(EKeys::MouseY)!=bool(Opt[11]))Pc->PlayerInput->InvertAxisKey(EKeys::MouseY);}
 Pc->ConsoleCommand(Opt[7]?TEXT("r.MotionBlurQuality 3"):TEXT("r.MotionBlurQuality 0"),false);
 Pc->ConsoleCommand(S::Printf(TEXT("Gamma %.2f"),1.8+.1*Opt[8]),false);
 UG::SetSoundMixClassOverride(GetWorld(),LoadObject<USoundMix>(nullptr,TEXT("/Game/Shelter12/Audio/Mix_Coast.Mix_Coast")),LoadObject<USoundClass>(nullptr,TEXT("/Engine/EngineSounds/Master.Master")),Opt[9]*.1f,1,.15f,true);
 UG::SetBaseSoundMix(GetWorld(),LoadObject<USoundMix>(nullptr,TEXT("/Game/Shelter12/Audio/Mix_Coast.Mix_Coast")));
 put(Pc->GetHUD(),TEXT("Captions"),Opt[12]);
 put(Pc->GetHUD(),TEXT("English"),Opt[19]);
 if(!Grades){Grades=NewObject<UPostProcessComponent>(Pc);Grades->bUnbound=true;Grades->Priority=200.f;Grades->RegisterComponent();}
 Grades->Settings.bOverride_BloomIntensity=true;Grades->Settings.BloomIntensity=Opt[17]?.68f:0.f;
 Grades->Settings.bOverride_MotionBlurAmount=true;Grades->Settings.MotionBlurAmount=Opt[7]?.45f:0.f;
 Grades->Settings.bOverride_FilmGrainIntensity=true;Grades->Settings.FilmGrainIntensity=Opt[18]?.32f:0.f;
 Pc->ConsoleCommand(Opt[17]?TEXT("r.BloomQuality 4"):TEXT("r.BloomQuality 0"),false);
}

bool UTideFlow::Pulse(float Dt){
 auto* W=GetWorld(); if(!W||W->bIsTearingDown)return false;
 auto* P=W->GetFirstPlayerController();
 if(!P||!P->GetPawn()||!P->GetHUD()||!P->IsLocalController())return true;
 Now=FPlatformTime::Seconds();
 if(!Ready){
 if(!P->GetHUD()->GetClass()->GetName().Contains(TEXT("Horizon")))return false;
 for(TActorIterator<AActor> It(W);It;++It){
  S K=It->GetClass()->GetName();
  if(K.RemoveFromStart(TEXT("BP_"))){K.RemoveFromEnd(TEXT("_C"));Actors.FindOrAdd(K)=*It;}
 }
 for(auto Path:{TEXT("Menus/MainMenu"),TEXT("Menus/Credits"),TEXT("HUD/GameHUD"),TEXT("Menus/Pause"),TEXT("Menus/HowToPlay"),TEXT("Settings/Settings"),TEXT("Menus/EscapeRoute"),TEXT("Endings/GameOver"),TEXT("Endings/Victory_Shelter"),TEXT("Endings/Victory_Helicopter"),TEXT("Menus/Loading"),TEXT("Core/ConfirmationDialog")}){
  S Cat,N;S(Path).Split(TEXT("/"),&Cat,&N);
  S Base=TEXT("/Game/UI/")+Cat+TEXT("/WBP_")+N;
  auto* Cl=LoadClass<UTideScreen>(nullptr,*(Base+TEXT(".WBP_")+N+TEXT("_C")));
  if(!Cl){UE_LOG(LogTemp,Error,TEXT("TideUI missing %s"),*Base);return false;}Classes.Add(N,Cl);
 }
 for(auto Path:{TEXT("Core/StyledButton"),TEXT("HUD/StatusBar"),TEXT("Notifications/AlertNotification"),TEXT("HUD/ObjectiveRow"),TEXT("HUD/FloorIndicator"),TEXT("Settings/SettingsRow")}){
 S Cat,N;S(Path).Split(TEXT("/"),&Cat,&N);
 S Base=TEXT("/Game/UI/")+Cat+TEXT("/WBP_")+N;
 if(auto* Cl=LoadClass<UTideScreen>(nullptr,*(Base+TEXT(".WBP_")+N+TEXT("_C"))))Classes.Add(N,Cl);
 }
 for(auto N:{TEXT("T_K1_01"),TEXT("T_K6_07"),TEXT("T_K6_12")}){
  S Path=TEXT("/Game/UI/Textures/")+S(N)+TEXT(".")+N;
  Art.Add(LoadObject<UTexture2D>(nullptr,*Path));
 }
 for(auto N:{TEXT("ManagerOffice/Audio/SW_MO_Tus"),TEXT("DeadEnd/Audio/SW_K4_Ipucu"),TEXT("Blackout/Audio/SW_K3_Uyari"),TEXT("DeadEnd/Audio/SW_K4_Nefes")}){
  S Path=N;int Last=0;Path.FindLastChar('/',Last);Sounds.Add(LoadObject<USoundBase>(nullptr,*(TEXT("/Game/Shelter12/Props/")+Path+TEXT(".")+Path.Mid(Last+1))));
 }
 Keys=NewObject<UInputComponent>(P);Keys->Priority=900;Keys->RegisterComponent();
 for(auto K:{EKeys::Escape,EKeys::T,EKeys::J,EKeys::Enter,EKeys::Up,EKeys::Down,EKeys::Left,EKeys::Right}){
  auto& B=Keys->BindKey(K,IE_Pressed,this,&UTideFlow::Key);
  B.bExecuteWhenPaused=true; B.bConsumeInput=K==EKeys::Escape||K==EKeys::J;
 }
 P->PushInputComponent(Keys);
 OldShown=P->GetHUD()->bShowHUD;
 Configure(false);Ready=true;P->GetHUD()->bShowHUD=false;
 if(auto*A=Actor(TEXT("Ascent")))P->SetViewTarget(A);
 UG::SetGamePaused(W,true);
 if(W->URL.HasOption(TEXT("TideRestart"))){Pending=TEXT("Start");Show(TEXT("Loading"));}else Show(TEXT("MainMenu"));
 UE_LOG(LogTemp,Display,TEXT("TideUI ready | %d sources"),Actors.Num());
 }
 if(Page==TEXT("Loading")&&Now-Since>.18f){
  if(Pending==TEXT("Start")){
   put(P->GetHUD(),TEXT("Front"),0);UG::SetGamePaused(W,false);Show(TEXT("GameHUD"));
  }else if(!Pending.IsEmpty()){
   FString Level=UG::GetCurrentLevelName(W,true);
   Pending.Empty();UG::OpenLevel(W,FName(*Level),true,Restart?TEXT("TideRestart"):TEXT(""));return false;
  }
 }
 if(Page==TEXT("GameHUD")||Page==TEXT("Inventory")||Page==TEXT("EscapeRoute")){
  Update();
 }
 if(Screen&&Screen->KitPage&&Screen->GetVisibility()!=ESlateVisibility::Collapsed){
 if(Page!=TEXT("HowToPlay")||Now-Since<1)Screen->SyncLayers();
 }else if(Screen&&Screen->GetCachedWidget().IsValid()&&Screen->GetVisibility()!=ESlateVisibility::Collapsed)Screen->GetCachedWidget()->Invalidate(EInvalidateWidgetReason::Paint);
 return true;
}
void UTideFlow::Show(const S& Name){
 auto* Pc=GetWorld()->GetFirstPlayerController();
 if(!Pc)return;
 auto* Cl=Classes.FindRef(Name==TEXT("Inventory")?TEXT("GameHUD"):Name).Get();
 if(!Cl)return;
 auto* New=CreateWidget<UTideScreen>(Pc,Cl);
 if(!New)return;
 if(Screen)Screen->RemoveFromParent();
 Page=Name;Screen=New;Screen->Flow=this;Since=Now;Hov=-1;Focus=0;Pressed=-1;Hits.Reset();Exam=false;
 if(Name==TEXT("Settings"))Draft=Opt;
 const bool game=Name==TEXT("GameHUD");
 Screen->Assemble();
 Screen->SetIsFocusable(!game);
 Screen->SetVisibility(game?ESlateVisibility::HitTestInvisible:ESlateVisibility::Visible);
 Screen->AddToViewport(120);
 Pc->bShowMouseCursor=!game;
 if(game){Pc->SetInputMode(FInputModeGameOnly());}
 else{
  FInputModeGameAndUI M; M.SetWidgetToFocus(Screen->TakeWidget());M.SetHideCursorDuringCapture(false);M.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);Pc->SetInputMode(M);
 }
 UE_LOG(LogTemp,Display,TEXT("TideUI page %s"),*Page);
}
void UTideFlow::AlertOnce(int Bit,bool Active,const S& Msg){
 int Mask=1<<Bit;
 if(Active&&!(OldFlags&Mask)){
 OldFlags|=Mask;Alert=Msg;Warn=Bit;AlarmEnd=Now+2.9;Sound(2,.22f,.78f+Bit*.056f);
 }else if(!Active)OldFlags&=~Mask;
}
void UTideFlow::Update(){
 auto* Pc=GetWorld()->GetFirstPlayerController();APawn* P=Pc->GetPawn();auto* A=Actor(TEXT("Ascent"));auto* Q=Actor(TEXT("Passage"));auto* G=Actor(TEXT("GazGorevi"));
 auto* State=Actor(TEXT("ShelterGameState"));
 const bool Special=num(P,TEXT("PowerMenu"))||num(P,TEXT("LiftMenu"))||num(Actor(TEXT("MO_Gorev")),TEXT("Mode"))>=2;
 Pc->GetHUD()->bShowHUD=Special;
 if(Page==TEXT("GameHUD"))Screen->SetVisibility(Special?ESlateVisibility::Collapsed:ESlateVisibility::HitTestInvisible);
 if(Special)return;
 int sec=int(num(State,TEXT("SecondsLeft"),360));
 Outcome=int(num(P,TEXT("Outcome")));
 if(Outcome){
 if(Outcome==2&&GetWorld()->GetTimeSeconds()-num(A,TEXT("ExitTime"))<10.7)return;
 Show(Outcome==1?TEXT("Victory_Shelter"):Outcome==2?TEXT("Victory_Helicopter"):TEXT("GameOver"));return;
 }
 bool bag=num(P,TEXT("BagOpen"))!=0;
 if(Page==TEXT("Inventory")&&!bag)Show(TEXT("GameHUD"));
 if(bag&&Page!=TEXT("Inventory")){
 TArray<UUserWidget*> All;
 UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(),All,UUserWidget::StaticClass(),true);
 for(auto* I:All){S K=I->GetClass()->GetName();if(K.StartsWith(TEXT("WBP_Item"))||K.StartsWith(TEXT("WBP_Inventory")))I->SetRenderOpacity(0);}
 Selection=FMath::Clamp(int(num(P,TEXT("Chosen"))),0,7);
 Show(TEXT("Inventory"));
 }
 for(int i=0;i<8;i++){
 int n=int(num(P,*(TEXT("Cell")+val(i))));
 if(n&&n!=Cells[i]){Picked=i;PickTime=Now;}
 Cells[i]=n;
 }
 if(num(A,TEXT("Opening")))return;
 if(sec!=LastSec&&sec<=30&&sec>0&&(sec<=10||sec%5==0))Sound(0,sec<=10?.45f:.22f,sec<=10?1.5f:1.2f);
 LastSec=sec;
 double arrival=105.; // BP_TsunamiManager starts the flood at SecondsLeft <= 255.
 AlertOnce(0,360-sec>=arrival-15&&360-sec<arrival,TEXT("TSUNAMİ YAKLAŞIYOR"));
 AlertOnce(1,num(Actor(TEXT("TsunamiManager")),TEXT("WaterZ"))>0,TEXT("SU SEVİYESİ YÜKSELİYOR"));
 AlertOnce(2,num(Q,TEXT("ElectricalHazardActive"))!=0,TEXT("ELEKTRİK KAÇAĞI"));
 AlertOnce(3,num(G,TEXT("Found"))&&!(num(G,TEXT("Closed"))!=0),TEXT("DOĞALGAZ KAÇAĞI"));
 AlertOnce(4,num(Actor(TEXT("EarthquakeManager")) ,TEXT("Active"))!=0,TEXT("ARTÇI DEPREM"));
 AlertOnce(5,num(Actor(TEXT("ElevatorCabin")) ,TEXT("Failure"))!=0,TEXT("ASANSÖR DEVRE DIŞI"));
 AlertOnce(6,num(P,TEXT("Oxygen"),100)<23,TEXT("OKSİJEN KRİTİK"));
 AlertOnce(7,num(Q,TEXT("CeilingBlockAt"))>0&&!num(Q,TEXT("CeilingBlockDone")),TEXT("YAPISAL ÇÖKME TEHLİKESİ"));
 AlertOnce(8,num(Q,TEXT("CeilingBlockDone"))!=0,TEXT("KAÇIŞ YOLU KAPANDI"));
 AlertOnce(9,sec<=60&&sec>0,TEXT("SON 60 SANİYE"));
 if(num(P,TEXT("Stamina"),100)<16&&Now>NextBreath){NextBreath=Now+7;Sound(3,.17f);}
 Tasks.Reset();Prompt.Empty();Talk.Empty();Speaker.Empty();Progress=0;
 S Next;
 for(int i=0;i<6;i++){
 auto* M=Actor(missions[i]);if(!M)continue;
 bool done=i==0?(num(M,TEXT("Closed"))!=0):i==1?(num(M,TEXT("Safe"))!=0):i==2?num(M,TEXT("Finished"))!=0:i==3?num(M,TEXT("Safe"))!=0:i==4?num(M,TEXT("DoneAt"))>0:i==5?(num(M,TEXT("RatSaved"))!=0):num(M,TEXT("Complete"))||num(M,TEXT("Completed"))||num(M,TEXT("Done"));
 if(done&&!Finished.Contains(labels[i])){Finished.Add(labels[i]);Completed=labels[i];CompletedEnd=Now+3;Sound(1,.35f);}
 if(!done&&(num(M,TEXT("HasGoal"))||num(M,TEXT("ShowGoal"))||(i==0&&num(M,TEXT("Found"))))){
 S title=str(M,TEXT("Goal"));if(title.IsEmpty())title=labels[i];Tasks.Add(title);}
 if(num(M,TEXT("HasPrompt"))||num(M,TEXT("ShowHint"))||num(M,TEXT("HudPrompt"))){
 Prompt=str(M,TEXT("Prompt"));if(Prompt.IsEmpty()&&i==0)Prompt=TEXT("Gaz vanasını kapat");}
 if(num(M,TEXT("Speaking"))||num(M,TEXT("HasSubtitle"))||num(M,TEXT("HudIntro"))||num(M,TEXT("HudComplete"))){
 Talk=str(M,TEXT("Subtitle"));
 if(Talk.IsEmpty()&&i==0)Talk=done?TEXT("Tamam, gaz kesildi. Buradan bir an önce çıkmalıyım."):TEXT("Bu ses de ne? Boru hasar görmüş... Gaz sızıyor. Vanayı kapatmam gerekiyor.");
 Speaker=str(M,TEXT("Speaker"));if(Speaker.IsEmpty())Speaker=labels[i];
 }
 if(num(M,TEXT("HasBanner"))||num(M,TEXT("ShowMessage"))){S msg=str(M,TEXT("Line"));if(msg.IsEmpty())msg=str(M,TEXT("Notice"));if(!msg.IsEmpty())Next=msg;}
 float v=float(num(M,TEXT("Progress")));if(v>0&&v<1&&(num(M,TEXT("Turning"))||num(M,TEXT("HasPrompt"))||num(M,TEXT("Force"))))Progress=v;
 }
 const double gameNow=GetWorld()->GetTimeSeconds();
 const bool doorHint=num(Q,TEXT("HintUntil"))>gameNow;
 if(Prompt.IsEmpty()&&doorHint)Prompt=str(Q,TEXT("DoorHint"));
 auto* neighbors=Actor(TEXT("NPCManager"));
 if(Talk.IsEmpty()&&num(neighbors,TEXT("SubtitleEnd"))>gameNow){
   S line=str(neighbors,TEXT("Subtitle"));
   if(!line.Split(TEXT("  /  "),&Speaker,&Talk)){Speaker=TEXT("Komşu");Talk=line;}
 }
 if(Prompt.IsEmpty()){
 if(auto* F=CastField<FObjectPropertyBase>(field(P,TEXT("LookTarget")))){
 auto* O=F->GetObjectPropertyValue_InContainer(P);if(IsValid(O)){Prompt=str(O,TEXT("Prompt"));if(Prompt.IsEmpty())Prompt=TEXT("Etkileşime geç");}}
 }
 if(Talk.IsEmpty()&&num(A,TEXT("Dinle"))){Talk=str(A,TEXT("Caption"));Speaker=TEXT("ANNE");}
 if(!Next.IsEmpty()){Popup=Next;PopupEnd=Now+.3f;}
 S nextGoal=doorHint?Goal:str(Q,TEXT("Brief"));
 if(!Tasks.IsEmpty())nextGoal=Tasks[0];
 if(nextGoal.IsEmpty())nextGoal=Opt[19]?TEXT("Find an escape route  /  J"):TEXT("Kaçış rotalarını incele  /  J");
 if(nextGoal!=Goal){Goal=nextGoal;GoalTime=Now;}
 bool close=num(G,TEXT("Turning"))||(num(P,TEXT("PlanNo"))>0&&num(P,TEXT("PlanSon"))>gameNow)||num(Actor(TEXT("MO_Gorev")),TEXT("Speaking"))||num(P,TEXT("ElSon"))>GetWorld()->GetTimeSeconds();
 Quiet=FMath::FInterpTo(Quiet,close?.05f:1.f,.04f,8.f);
}

void UTideFlow::Floors(){Expanded=!Expanded;}
void UTideFlow::Route(){Show(Page==TEXT("EscapeRoute")?TEXT("GameHUD"):TEXT("EscapeRoute"));}
void UTideFlow::Back(){
 if(Page==TEXT("Inventory")){put(GetWorld()->GetFirstPlayerController()->GetPawn(),TEXT("BagOpen"),0);Show(TEXT("GameHUD"));}
 else if(Page==TEXT("GameHUD")){
 if(GetWorld()->GetFirstPlayerController()->GetHUD()->bShowHUD)return;
 UG::SetGamePaused(GetWorld(),true);Show(TEXT("Pause"));
 }else if(Page==TEXT("Pause")){UG::SetGamePaused(GetWorld(),false);Show(TEXT("GameHUD"));}
 else if(Page==TEXT("EscapeRoute"))Route();
 else if(Page==TEXT("Credits"))Show(TEXT("MainMenu"));
 else if(Page==TEXT("ConfirmationDialog"))Show(TEXT("Pause"));
 else if(Page==TEXT("Settings")||Page==TEXT("HowToPlay"))Show(Previous);
 else if(Page==TEXT("MainMenu")){Exam=false;Screen->InvalidateLayoutAndVolatility();}
}
void UTideFlow::Key(FKey K){
 if(Now-ClickTime<.09f)return;
 if(K==EKeys::Escape){Back();return;}
 if(Page==TEXT("GameHUD")){
 if(!GetWorld()->GetFirstPlayerController()->GetHUD()->bShowHUD){
 if(K==EKeys::T)Floors();else if(K==EKeys::J)Route();}
 return;
 }
 if(Page==TEXT("Inventory")&&K==EKeys::Tab){Back();return;}
 if(Page==TEXT("EscapeRoute")&&K==EKeys::J){Route();return;}
 
 if(!Hits.Num())return;
 if(K==EKeys::Down||K==EKeys::Right||K==EKeys::Up||K==EKeys::Left){
 Focus=(Focus+(K==EKeys::Down||K==EKeys::Right?1:-1)+Hits.Num())%Hits.Num();Hov=Hits[Focus].Id;Glow=Now;Sound(0,.11f);}
 else if(K==EKeys::Enter&&Hits.IsValidIndex(Focus))Command(Hits[Focus].Id);
}
void UTideFlow::Command(int32 Code){
 if(!Ready||!GetWorld()||!GetWorld()->GetFirstPlayerController())return;
 if(Code==81){Back();return;}if(Code==82){Route();return;}if(Code==83){Floors();return;}
 auto* P=GetWorld()->GetFirstPlayerController();
 ClickTime=Now;Sound(0,.26f,.91f);
 if(Code==0){Pending=TEXT("Start");Show(TEXT("Loading"));}
 else if(Code==2||Code==3){Previous=Page;Lesson=0;Show(Code==2?TEXT("Settings"):TEXT("HowToPlay"));}
 else if(Code==4){Show(TEXT("Credits"));}
 else if(Code==5){P->ConsoleCommand(TEXT("quit"));}
 else if(Code==85||Code==86){RouteFocus=Code-85;}
 else if(Code>=200&&Code<=205){int n=option13(Section,Code-200);if(n>=0)Draft[n]=(Draft[n]+1)%limits[n];}
 else if(Code==6){Back();}
 else if(Code==7||Code==8){
 Restart=Code==7;
 if(Page==TEXT("Pause"))Show(TEXT("ConfirmationDialog"));
 else Command(9);
 }else if(Code==9){Pending=TEXT("Reload");Show(TEXT("Loading"));}
 else if(Code>=20&&Code<28){Selection=Code-20;put(P->GetPawn(),TEXT("Chosen"),Selection);Exam=false;}
 else if(Code==30||Code==32){
 int n=Cells[Selection];if(n==-1||n>0){
 put(P->GetPawn(),TEXT("Chosen"),Selection);put(P->GetPawn(),TEXT("DoAction"),Code==30?0:4);invoke(P->GetPawn(),TEXT("GridAction"));}
 }else if(Code==31){Exam=!Exam;}
 else if(Code>=40&&Code<44){Section=Code-40;Focus=Section;}
 else if(Code==60){Configure(true);Back();}
 else if(Code==61){Draft.Reset();Draft.Append(starts,20);}
 else if(Code>=100&&Code<134){int i=(Code-100)/2;Draft[i]=(Draft[i]+(Code%2?1:-1)+limits[i])%limits[i];}
 else if(Code==71||Code==72){Lesson=(Lesson+(Code==71?3:1))%4;}
}
int UTideFlow::Hit(const FGeometry& G,V ScreenPt){
 auto p=G.AbsoluteToLocal(ScreenPt);auto Size=G.GetLocalSize();double z=FMath::Min(Size.X/1920.,Size.Y/1080.);
 V local=(V(p)-V(Size)*.5f)/z+V(960,540);
 for(int i=0;i<Hits.Num();i++){auto& R=Hits[i];auto d=local-R.Pos;if(d.X>=0&&d.Y>=0&&d.X<R.Size.X&&d.Y<R.Size.Y){Focus=i;return R.Id;}}return -1;
}
FReply UTideScreen::NativeOnMouseMove(const FGeometry& G,const FPointerEvent& E){
 if(KitPage||!Flow.IsValid())return FReply::Unhandled();
 int i=Flow->Hit(G,E.GetScreenSpacePosition());
 if(i!=Flow->Hov){Flow->Hov=i;Flow->Glow=Flow->Now;if(i>=0)Flow->Sound(0,.09f,1.2f);}
 return FReply::Handled();
}
FReply UTideScreen::NativeOnMouseButtonDown(const FGeometry& G,const FPointerEvent& E){
 if(KitPage)return FReply::Unhandled();
 if(Flow.IsValid())Flow->Pressed=Flow->Hit(G,E.GetScreenSpacePosition());
 return FReply::Handled();
}
FReply UTideScreen::NativeOnMouseButtonUp(const FGeometry& G,const FPointerEvent& E){
 if(KitPage)return FReply::Unhandled();
 if(Flow.IsValid()){int i=Flow->Hit(G,E.GetScreenSpacePosition());if(i>=0&&i==Flow->Pressed&&E.GetEffectingButton()==EKeys::LeftMouseButton)Flow->Command(i);if(Flow.IsValid())Flow->Pressed=-1;}
 return FReply::Handled();
}
FReply UTideScreen::NativeOnKeyDown(const FGeometry& G,const FKeyEvent& E){
 if(!Flow.IsValid())return FReply::Unhandled();
 if(!E.IsRepeat())Flow->Key(E.GetKey());
 return FReply::Handled();
}
int32 UTideScreen::NativePaint(const FPaintArgs& Args,const FGeometry& Geo,const FSlateRect& Clip,FSlateWindowElementList& Out,int32 L,const FWidgetStyle& Style,bool Enabled)const{
 if(KitPage)return Super::NativePaint(Args,Geo,Clip,Out,L,Style,Enabled);
 if(Flow.IsValid()&&Flow->GetWorld()&&Flow->GetWorld()->GetFirstPlayerController()&&Flow->GetWorld()->GetFirstPlayerController()->GetPawn())return Flow->Render(Geo,Out,L);
 return Super::NativePaint(Args,Geo,Clip,Out,L,Style,Enabled);
}

int32 UTideFlow::Render(const FGeometry& G,FSlateWindowElementList& O,int32 L){
 using D=FSlateDrawElement;
 const auto None=ESlateDrawEffect::None;
 auto size=G.GetLocalSize();
 if(size.X<=0||size.Y<=0)return L;
 bool hud=false;
 float z=FMath::Min(float(size.X/1920.),float(size.Y/1080.));
 float anim=FMath::SmoothStep(0.f,.24f,float(Now-Since));
 float unit=z*(hud?.90f+.05f*Opt[14]:1.f);
 FVector2f origin(float(size.X*.5f)-unit*960,float(size.Y*.5f)-unit*(540-(hud?0:(1-anim)*18)));
 auto geom=[&](float x,float y,float w,float h){return G.ToPaintGeometry(FVector2f(w,h),FSlateLayoutTransform(unit,origin+FVector2f(x,y)*unit));};
 auto box=[&](float x,float y,float w,float h,C c){
 if(w<=0||h<=0||c.A<.002f)return;
 D::MakeBox(O,++L,geom(x,y,w,h),FCoreStyle::Get().GetBrush("WhiteBrush"),None,c);};
 auto bg=[&](C c){D::MakeBox(O,++L,G.ToPaintGeometry(),FCoreStyle::Get().GetBrush("WhiteBrush"),None,c);};
 auto img=[&](float x,float y,float w,float h,float u,float v,float a,float b,float opacity=1.f,int idx=0){
 if(!Art.IsValidIndex(idx)||!Art[idx])return;
 FSlateBrush brush;brush.DrawAs=ESlateBrushDrawType::Image;brush.SetResourceObject(Art[idx]);
 if(!idx)brush.SetUVRegion(FBox2f(FVector2f(u/1672,v/941),FVector2f((u+a)/1672,(v+b)/941)));
 D::MakeBox(O,++L,geom(x,y,w,h),&brush,None,fade(C::White,opacity));};
 auto line=[&](float x,float y,float a,float b,C c,float t=1.5f){
 TArray<FVector2f> pts={FVector2f(x,y),FVector2f(a,b)};
 D::MakeLines(O,++L,geom(0,0,1920,1080),pts,None,c,true,t);};
 auto frame=[&](float x,float y,float w,float h,C c,float t=1.f){
 box(x+7,y,w-14,t,c);box(x+7,y+h-t,w-14,t,c);box(x,y+7,t,h-14,c);box(x+w-t,y+7,t,h-14,c);
 line(x,y+7,x+7,y,c,t);line(x+w-7,y,x+w,y+7,c,t);line(x,y+h-7,x+7,y+h,c,t);line(x+w-7,y+h,x+w,y+h-7,c,t);};
 auto measure=FSlateApplication::Get().GetRenderer()->GetFontMeasureService();
 auto text=[&](float x,float y,S s,int pt,C c,float max=1000.f,int align=0,bool bold=false){
 if(s.IsEmpty()||c.A<.01f)return;
 s.ReplaceInline(TEXT("\n"),TEXT(" "));
 auto f=FCoreStyle::GetDefaultFontStyle(bold?"Bold":"Regular",pt);
 auto dim=measure->Measure(s,f);
 if(dim.X>max){f.Size=FMath::Max(11,FMath::FloorToInt(pt*max/dim.X));dim=measure->Measure(s,f);}
 while(dim.X>max&&s.Len()>4){s=s.Left(s.Len()-4)+TEXT("…");dim=measure->Measure(s,f);}
 x-=dim.X*align*.5f;
 D::MakeText(O,++L,geom(x,y,dim.X+3,dim.Y+2),s,f,None,c);};
 auto panel=[&](float x,float y,float w,float h,C edge,float alpha=1.f){
 box(x,y,w,h,fade(Ink,.84f*alpha));frame(x,y,w,h,fade(Gray,.36f*alpha));
 box(x+8,y,w*.38f,2,fade(edge,alpha));box(x,y+7,3,24,fade(edge,alpha));};
 auto wave=[&](float x,float y,float w,C c){
 float mid=x+w*.53f;line(x,y,mid-22,y,c);line(mid-22,y,mid-13,y-6,c);line(mid-13,y-6,mid-6,y+11,c);line(mid-6,y+11,mid,y-21,c,2);line(mid,y-21,mid+7,y+5,c);line(mid+7,y+5,mid+17,y,c);line(mid+17,y,x+w,y,c);};
 Hits.Reset();
 auto theme=[&](const TCHAR* name,C fallback){
 auto* Cl=Classes.FindRef(name).Get();if(!Cl)return fallback;
 auto c=Cl->GetDefaultObject<UTideScreen>()->Accent;
 return c==C::White?fallback:c;};
 auto region=[&](int code,float x,float y,float w,float h){if(code>=0)Hits.Add(FTideHit{V(x,y),V(w,h),code});};
 auto button=[&](int code,float x,float y,float w,float h,S s,bool active=false){
 bool off=code<0;
 bool sel=!off&&(active||Hov==code||(Hov<0&&Focus==Hits.Num()));
 float f=Hov==code?FMath::SmoothStep(0.f,.16f,float(Now-Glow)):1;
 region(code,x,y,w,h);
 box(x,y,w,h,fade(Plate,.68f));
 if(sel){for(int i=0;i<12;i++)box(x+w*i/12.f,y,w/12.f+.1f,h,fade(Red,(.32f+f*.5f)*(1-i/13.f)));
 frame(x,y,w,h,fade(theme(TEXT("StyledButton"),Hot),.88f),1.4);box(x,y+7,4,h-14,Snow);}
 else frame(x,y,w,h,fade(Gray,off?.17f:.36f));
 float n=Pressed==code&&!off?3:0;
 text(x+16+(sel?6*f:0),y+h*.5f-16+n,s,19,off?fade(Gray,.62f):Snow,w-33,0,sel);
 };
 auto heading=[&](S s){text(180,97,s,35,Snow,1000,0,true);wave(180,171,580,Red);text(1740,115,TEXT("SIĞINAK    /    12"),15,Gray,320,2,true);};
 int sec=FMath::Clamp(int(num(Actor(TEXT("ShelterGameState")),TEXT("SecondsLeft"),360)),0,360);
 if(Page==TEXT("Loading")){
 bg(Ink);img(0,0,1920,1080,0,0,1672,941,.64f);
 text(176,631,TEXT("TSUNAMİ KAÇIŞI   /   SIĞINAK 12"),32,Snow,1100,0,true);
 text(176,724,TEXT("YÜKLENİYOR"),25,Snow);wave(175,799,610,Blue);
 text(176,846,TEXT("T ile su seviyesini, J ile kaçış rotalarını kontrol et."),18,Gray);
 }else if(Page==TEXT("Pause")||Page==TEXT("ConfirmationDialog")){
 bg(fade(Ink,.78f));
 if(Page==TEXT("Pause")){heading(TEXT("DURAKLATILDI"));panel(178,251,606,522,Red);
 const TCHAR* names[]={TEXT("Oyuna Dön"),TEXT("Ayarlar"),TEXT("Nasıl Oynanır?"),TEXT("Yeniden Başlat"),TEXT("Ana Menü")};int codes[]={6,2,3,7,8};
 for(int i=0;i<5;i++)button(codes[i],226,305+84*i,500,66,names[i]);
 text(1715,827,clock12(sec),67,Snow,440,2,true);text(1715,940,TEXT("KALAN SÜRE"),19,Gray,440,2);
 }else{panel(575,365,770,326,Red);text(960,408,Restart?TEXT("Yeniden başlatılsın mı?"):TEXT("Ana menüye dönülsün mü?"),26,Snow,707,1,true);text(960,490,TEXT("Mevcut kaçış ilerlemesi kaybolacak."),17,Gray,689,1);
 button(6,636,573,286,63,TEXT("Vazgeç"));button(9,970,573,308,63,TEXT("Onayla"));}
 }else{
 auto* Pc=GetWorld()->GetFirstPlayerController();
 APawn* P=Pc->GetPawn();auto* Q=Actor(TEXT("Passage"));
 int floorIndex=FMath::Clamp(int(P->GetActorLocation().Z/300.),0,12);
 bool won=Outcome==1||Outcome==2;
 bg(Ink);img(0,0,1850,1080,0,0,0,0,.75f,Outcome==1?1:2);box(900,0,1020,1080,fade(Ink,.9f));
 for(int i=0;i<20;i++)box(603+i*20,0,20,1080,fade(Ink,i/20.f));
 text(1032,164,won?TEXT("HAYATTA KALDIN"):TEXT("OYUN BİTTİ"),54,won?Snow:Hot,807,0,true);
 wave(1034,284,680,won&&Outcome==2?Blue:Red);
 S why=str(P,TEXT("LastCause"));if(!sec)why=TEXT("Süre doldu.");
 text(1035,326,won?(Outcome==1?TEXT("SIĞINAK FİNALİ"):TEXT("HELİKOPTER FİNALİ")):why,24,Snow,750);
 text(1035,423,(won?TEXT("Kalan süre     "):TEXT("Hayatta kalma     "))+clock12(won?sec:360-sec),19,Gray);
 text(1035,486,TEXT("Tamamlanan hedefler     ")+val(int(num(Q,TEXT("Goals")))),19,Gray);
 text(1035,549,won?TEXT("Kurtarılan komşular     ")+val(int(num(Actor(TEXT("NPCManager")),TEXT("Rescued")))):TEXT("Ulaşılan kat     ")+val(floorIndex),19,Gray);
 if(num(Actor(TEXT("SonNefes")),TEXT("RatSaved")))text(1035,616,TEXT("ÖZEL BAŞARI    /    Fareyi kurtardın"),18,Gold);
 button(7,1035,730,548,70,TEXT("Yeniden Başla"));button(8,1035,818,548,70,TEXT("Ana Menü"));
 }
 if(!hud&&anim<1)bg(fade(Ink,1-anim));
 return L;
}

