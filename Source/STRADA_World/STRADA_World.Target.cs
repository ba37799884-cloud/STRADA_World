using UnrealBuildTool;
using System.Collections.Generic;
public class STRADA_WorldTarget : TargetRules
{
    public STRADA_WorldTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("STRADA_World");
    }
}
