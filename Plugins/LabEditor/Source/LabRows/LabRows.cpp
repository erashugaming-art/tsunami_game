#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
#include "Engine/Blueprint.h"
#include "Engine/DataTable.h"
#include "Engine/UserDefinedEnum.h"
#include "StructUtils/UserDefinedStruct.h"
#include "UserDefinedStructure/UserDefinedStructEditorData.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/EnumEditorUtils.h"
#include "Kismet2/StructureEditorUtils.h"
#include "EdGraphSchema_K2.h"
#include "K2Node_GetDataTableRow.h"
IMPLEMENT_MODULE(FDefaultModuleImpl,LabRows)
static void Rows(const TArray<FString>& A){
 if(A.Num()<2||!A[1].StartsWith(TEXT("/Game/Shelter12/Blueprints/Disaster/")))return;
 if(A[0]==TEXT("enum")){
 auto E=LoadObject<UUserDefinedEnum>(nullptr,*A[1]);if(!E)return;
 for(int i=2;i<A.Num();i++){
 if(E->NumEnums()-1<=i-2)FEnumEditorUtils::AddNewEnumeratorForUserDefinedEnum(E);
 FEnumEditorUtils::SetEnumeratorDisplayName(E,i-2,FText::FromString(A[i]));
 }return;}
 if(A[0]==TEXT("struct")){
 auto S=LoadObject<UUserDefinedStruct>(nullptr,*A[1]);if(!S)return;
 using U=FStructureEditorUtils;
 for(int i=2;i+1<A.Num();i+=2){
 FEdGraphPinType T; T.PinCategory=FName(*A[i+1]);
 if(A[i+1].StartsWith(TEXT("/Game/"))){T.PinCategory=UEdGraphSchema_K2::PC_Byte;T.PinSubCategoryObject=LoadObject<UUserDefinedEnum>(nullptr,*A[i+1]);}
 if(T.PinCategory==UEdGraphSchema_K2::PC_Real)T.PinSubCategory=UEdGraphSchema_K2::PC_Double;
 int idx=(i-2)/2;
 if(U::GetVarDesc(S).Num()<=idx)U::AddVariable(S,T);
 if(!U::GetVarDesc(S).IsValidIndex(idx))return;
 FGuid Guid=U::GetVarDesc(S)[idx].VarGuid;
 U::ChangeVariableType(S,Guid,T);
 U::RenameVariable(S,Guid,A[i]);
 }return;}
 if(A[0]==TEXT("row")&&A.Num()==3){
 auto B=LoadObject<UBlueprint>(nullptr,*A[1]);auto D=LoadObject<UDataTable>(nullptr,*A[2]);if(!B||!D)return;
 auto G=B->UbergraphPages[0].Get();
 auto N=NewObject<UK2Node_GetDataTableRow>(G);
 G->AddNode(N,false,false);N->CreateNewGuid();N->PostPlacedNewNode();N->AllocateDefaultPins();
 auto Schema=GetDefault<UEdGraphSchema_K2>();
 auto Pin=N->FindPinChecked(TEXT("DataTable"));Schema->TrySetDefaultObject(*Pin,D);
 N->PinDefaultValueChanged(Pin);
 for(auto P:N->Pins)if(P->Direction==EGPD_Output&&P->PinType.PinCategory==UEdGraphSchema_K2::PC_Struct){Schema->SplitPin(P);break;}
 }
}
static FAutoConsoleCommand C(TEXT("LabRows"),TEXT("Author event rows"),FConsoleCommandWithArgsDelegate::CreateStatic(&Rows));
