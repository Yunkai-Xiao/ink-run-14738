using UnrealBuildTool;

public class InkRun : ModuleRules
{
    public InkRun(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core", "CoreUObject", "Engine", "InputCore", "SlateCore", "Slate"
        });
    }
}
