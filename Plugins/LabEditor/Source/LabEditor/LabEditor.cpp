#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
#include "Engine/Blueprint.h"
#include "Engine/UserDefinedEnum.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/EnumEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "EdGraphSchema_K2.h"
#include "K2Node_Event.h"
#include "K2Node_CustomEvent.h"
#include "K2Node_CallDelegate.h"
#include "K2Node_AddDelegate.h"
IMPLEMENT_MODULE(FDefaultModuleImpl,LabEditor)
static void LabEdit(const TArray<FString>& A){
 if(A.Num()<2 || !A[1].StartsWith(TEXT("/Game/Shelter12/Blueprints/")))return;
 if(A[0]==TEXT("enum")){
 auto E=LoadObject<UUserDefinedEnum>(nullptr,*A[1]); if(!E)return;
 for(int i=0;i<E->NumEnums()-1;i++){
 UE_LOG(LogTemp,Display,TEXT("IV enum %d %s"),i,*E->GetDisplayNameTextByIndex(i).ToString());
 if(A.Num()==E->NumEnums()+1 && A[i+2]!=E->GetDisplayNameTextByIndex(i).ToString()) FEnumEditorUtils::SetEnumeratorDisplayName(E,i,FText::FromString(A[i+2]));
 }return;}
 auto B=LoadObject<UBlueprint>(nullptr,*A[1]);if(!B||B->UbergraphPages.IsEmpty())return;
 auto G=B->UbergraphPages[0].Get();
 if(A[0]==TEXT("signal")||A[0]==TEXT("listen")){
 bool Local=A[0]==TEXT("signal");
 FName Name(TEXT("OnEarthquake"));
 auto M=Local?B:LoadObject<UBlueprint>(nullptr,TEXT("/Game/Shelter12/Blueprints/Disaster/BP_EarthquakeManager.BP_EarthquakeManager"));
 if(!M)return;
 if(Local&&!FBlueprintEditorUtils::GetDelegateSignatureGraphByName(B,Name)){
 FEdGraphPinType T;T.PinCategory=UEdGraphSchema_K2::PC_MCDelegate;
 if(!FBlueprintEditorUtils::AddMemberVariable(B,Name,T))return;
 auto D=FBlueprintEditorUtils::CreateNewGraph(B,Name,UEdGraph::StaticClass(),UEdGraphSchema_K2::StaticClass());
 D->bEditable=false;
 B->DelegateSignatureGraphs.Add(D);
 GetDefault<UEdGraphSchema_K2>()->CreateDefaultNodesForGraph(*D);
 GetDefault<UEdGraphSchema_K2>()->CreateFunctionGraphTerminators(*D,(UFunction*)nullptr);
 FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(B);
 FKismetEditorUtilities::CompileBlueprint(B);
 }
 auto Prop=FindFProperty<FMulticastDelegateProperty>(M->GeneratedClass,Name);if(!Prop)return;
 UK2Node_BaseMCDelegate* Node=Local?static_cast<UK2Node_BaseMCDelegate*>(NewObject<UK2Node_CallDelegate>(G)):static_cast<UK2Node_BaseMCDelegate*>(NewObject<UK2Node_AddDelegate>(G));
 Node->SetFromProperty(Prop,Local,M->GeneratedClass);
 G->AddNode(Node,false,false);Node->CreateNewGuid();Node->PostPlacedNewNode();Node->AllocateDefaultPins();Node->NodePosX=1800;Node->NodePosY=400;
 }
 if(A[0]==TEXT("interface")){
 auto I=LoadObject<UClass>(nullptr,TEXT("/Game/Shelter12/Blueprints/Doors/BPI_Interactable.BPI_Interactable_C"));
 if(!I)return;
 UK2Node_Event* Hit=nullptr;
 for(auto N:G->Nodes)if(auto V=Cast<UK2Node_Event>(N))if(V->EventReference.GetMemberName()==TEXT("ReceiveAnyDamage"))Hit=V;
 if(!Hit || B->GeneratedClass->ImplementsInterface(I))return;
 B->Modify();
 if(!FBlueprintEditorUtils::ImplementNewInterface(B,I->GetClassPathName()))return;
 int32 Y=Hit->NodePosY-250;auto V=FKismetEditorUtilities::AddDefaultEventNode(B,G,TEXT("Interact"),I,Y);
 if(V){
 V->NodePosX=Hit->NodePosX;
 auto Then=Hit->FindPin(UEdGraphSchema_K2::PN_Then);
 if(Then)for(auto To:Then->LinkedTo)V->FindPinChecked(UEdGraphSchema_K2::PN_Then)->MakeLinkTo(To);
 }
 FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(B);
 }
}
static FAutoConsoleCommand Cmd(TEXT("LabEdit"),TEXT("Lab Blueprint editing"),FConsoleCommandWithArgsDelegate::CreateStatic(&LabEdit));
