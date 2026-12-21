#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Subsystems/WorldSubsystem.h"
#include "Containers/Ticker.h"
#include "Components/Button.h"
#include "TideScreen.generated.h"

class UTideFlow;
class USoundBase;
class UTexture2D;
UCLASS()
class TIDEUI_API UTideAction : public UButton {
 GENERATED_BODY()
public:
 int32 Code=-1;
 TWeakObjectPtr<UTideFlow> OwnerFlow;
 UFUNCTION() void ActivateTide();
 UFUNCTION() void EnterTide();
 UFUNCTION() void LeaveTide();
};
UCLASS(Blueprintable)
class TIDEUI_API UTideScreen : public UUserWidget {
 GENERATED_BODY()
public:
 UPROPERTY(EditDefaultsOnly,Category="Shelter") FLinearColor Accent=FLinearColor::White;
 UPROPERTY(EditDefaultsOnly,Category="Shelter") float TextScale=1;
 TWeakObjectPtr<UTideFlow> Flow;
 int KitPage=0;
 UPROPERTY(Transient) TObjectPtr<class UCanvasPanel> Canvas;
 UPROPERTY(Transient) TMap<int32,TObjectPtr<UWidget>> Layers;
 TMap<int32,FString> Captions;
 TMap<int32,int32> States;
 TArray<TSharedPtr<const FCompositeFont>> Faces;
 void Assemble();
 void SyncLayers();
 void Label(int Id,const FString& Value);
 void ImageAt(int Id,const TCHAR* Texture);
 void VisibleLayer(int Id,bool bOn);
 void StyleAt(int Id,const TCHAR* Normal,const TCHAR* Selected,bool bSelected);
 UTexture2D* Texture(const FString& Key);
 virtual int32 NativePaint(const FPaintArgs&,const FGeometry&,const FSlateRect&,FSlateWindowElementList&,int32,const FWidgetStyle&,bool) const override;
 virtual FReply NativeOnMouseButtonDown(const FGeometry&,const FPointerEvent&) override;
 virtual FReply NativeOnMouseButtonUp(const FGeometry&,const FPointerEvent&) override;
 virtual FReply NativeOnMouseMove(const FGeometry&,const FPointerEvent&) override;
 virtual FReply NativeOnKeyDown(const FGeometry&,const FKeyEvent&) override;
};
struct FTideHit { FVector2D Pos,Size; int Id; };
UCLASS()
class TIDEUI_API UTideFlow : public UWorldSubsystem {
 GENERATED_BODY()
public:
 virtual void OnWorldBeginPlay(UWorld&) override;
 virtual void Deinitialize() override;
 UFUNCTION(BlueprintPure,Category="Shelter",meta=(WorldContext="Context")) static UTideFlow* FindFlow(UObject* Context);
 UFUNCTION(BlueprintCallable,Category="Shelter") void Command(int32 Code);
 UPROPERTY(BlueprintReadOnly,Category="Shelter") FString Page;
 UPROPERTY(Transient) TObjectPtr<UTideScreen> Screen;
 UPROPERTY(Transient) TMap<FString,TObjectPtr<UTexture2D>> Kit;
 UPROPERTY(Transient) TObjectPtr<class UPostProcessComponent> Grades;
 int RouteFocus=-1;
 UPROPERTY(Transient) TMap<FString,TObjectPtr<UClass>> Classes;
 UPROPERTY(Transient) TArray<TObjectPtr<UTexture2D>> Art;
 UPROPERTY(Transient) TArray<TObjectPtr<USoundBase>> Sounds;
 UPROPERTY(Transient) TObjectPtr<class UInputComponent> Keys;
 TMap<FString,TWeakObjectPtr<AActor>> Actors;
 TArray<FTideHit> Hits;
 TArray<int> Opt,Draft;
 TArray<FString> Tasks;
 TArray<FString> Finished;
 FString Alert,Goal,Prompt,Talk,Speaker,Previous,Popup,Pending,Completed;
 int Cells[8]={},Selection=0,Section=0,Lesson=0,Hov=-1,Pressed=-1,Focus=0,LastSec=361,Warn=0,OldFlags=0,LastGoals=-1,Outcome=0,Picked=-1;
 float Progress=0,Quiet=1;
 double Now=0,Since=0,AlarmEnd=0,PopupEnd=0,Glow=0,GoalTime=0,NextBreath=0,ClickTime=0,CompletedEnd=0,PickTime=0;
 bool Ready=false,Expanded=false,Exam=false,Restart=false,OldShown=true;
 FTSTicker::FDelegateHandle Handle;
 bool Pulse(float);
 void Show(const FString&);
 void Sound(int,float=0.25f,float=1);
 void Configure(bool);
 void Update();
 void Back();
 void Floors();
 void Route();
 void Key(FKey);
 void AlertOnce(int,bool,const FString&);
 int Hit(const FGeometry&,FVector2D);
 AActor* Actor(const FString&) const;
 int32 Render(const FGeometry&,FSlateWindowElementList&,int32);
};
