#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
#include "Editor.h"
#include "EngineUtils.h"
#include "ActorFactories/ActorFactory.h"
#include "Builders/CubeBuilder.h"
#include "NavMesh/NavMeshBoundsVolume.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/Composites/BTComposite_Sequence.h"
#include "BehaviorTree/Tasks/BTTask_Wait.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Int.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
IMPLEMENT_MODULE(FDefaultModuleImpl, LabAI)
static void Author(const TArray<FString>& A){
 auto W=GEditor->GetEditorWorldContext().World();
 if(!W||W->GetName()!=TEXT("L_IlkMekanikler")||A.IsEmpty())return;
 if(A[0]==TEXT("nav")){
 ANavMeshBoundsVolume* V=nullptr;
 for(TActorIterator<ANavMeshBoundsVolume> It(W);It;++It)if(It->GetActorLabel()==TEXT("LabAI_Bounds"))V=*It;
 if(!V){
 V=W->SpawnActor<ANavMeshBoundsVolume>();V->SetActorLabel(TEXT("LabAI_Bounds"));
 auto C=NewObject<UCubeBuilder>();C->X=10500;C->Y=5200;C->Z=4400;
 UActorFactory::CreateBrushForVolumeActor(V,C);
 V->SetActorLocation(FVector(3700,0,1900));V->PostEditMove(true);
 }
 if(auto NS=FNavigationSystem::GetCurrent<UNavigationSystemV1>(W)){NS->OnNavigationBoundsUpdated(V);NS->Build();}
 }
 if(A[0]==TEXT("tree")){
 auto BT=LoadObject<UBehaviorTree>(nullptr,TEXT("/Game/Shelter12/Blueprints/AI/BT_NPC.BT_NPC"));
 auto BB=LoadObject<UBlackboardData>(nullptr,TEXT("/Game/Shelter12/Blueprints/AI/BB_NPC.BB_NPC"));
 auto T=LoadClass<UBTTaskNode>(nullptr,TEXT("/Game/Shelter12/Blueprints/AI/BP_NPCDecide.BP_NPCDecide_C"));
 if(!BT||!BB||!T)return;
 BB->Modify();BT->Modify();
 if(BB->Keys.Num()==0){
 FBlackboardEntry K;K.EntryName=TEXT("State");K.KeyType=NewObject<UBlackboardKeyType_Int>(BB);BB->Keys.Add(K);
 K.EntryName=TEXT("Destination");K.KeyType=NewObject<UBlackboardKeyType_Vector>(BB);BB->Keys.Add(K);
 }
 BT->BlackboardAsset=BB;
 auto S=NewObject<UBTComposite_Sequence>(BT);BT->RootNode=S;
 FBTCompositeChild C;C.ChildTask=NewObject<UBTTaskNode>(BT,T);S->Children.Add(C);
 auto Wait=NewObject<UBTTask_Wait>(BT);Wait->WaitTime=.35f;Wait->RandomDeviation=.04f;C.ChildTask=Wait;S->Children.Add(C);
 BB->PostEditChange();BT->PostEditChange();
 UE_LOG(LogTemp,Display,TEXT("IV tree authored"));
 }}
static FAutoConsoleCommand Cmd(TEXT("LabAI"),TEXT("Build lab navigation or tree"),FConsoleCommandWithArgsDelegate::CreateStatic(&Author));
