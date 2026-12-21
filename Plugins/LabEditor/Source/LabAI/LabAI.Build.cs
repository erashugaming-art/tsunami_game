using UnrealBuildTool; public class LabAI:ModuleRules {public LabAI(ReadOnlyTargetRules t):base(t){PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs; PrivateDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","UnrealEd","BlueprintGraph","Kismet","KismetCompiler","AIModule","NavigationSystem"});}}

