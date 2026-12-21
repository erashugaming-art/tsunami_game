using UnrealBuildTool;
public class TideUI: ModuleRules {
 public TideUI(ReadOnlyTargetRules Target):base(Target) {
  PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
  RuntimeDependencies.Add("$(PluginDir)/Resources/Fonts/...", StagedFileType.UFS);
  PublicDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","InputCore","Slate","SlateCore","UMG","ApplicationCore"});
 }
}
