using UnrealBuildTool;
using System.Collections.Generic;
public class STRADA_WorldEditorTarget : TargetRules
{
    public STRADA_WorldEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("STRADA_World");
    }
}
