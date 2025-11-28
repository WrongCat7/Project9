using UnrealBuildTool;
using System.Collections.Generic;

public class Project9ServerTarget : TargetRules
{
    public Project9ServerTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Server;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("Project9");
    }
}
