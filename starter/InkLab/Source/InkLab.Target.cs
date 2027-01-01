using UnrealBuildTool;

public class InkLabTarget : TargetRules
{
    public InkLabTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("InkLab");
    }
}
