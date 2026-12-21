using UnrealBuildTool; public class LabRows:ModuleRules {public LabRows(ReadOnlyTargetRules t):base(t){PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs; PrivateDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","UnrealEd","BlueprintGraph","Kismet","KismetCompiler"});}}

