using UnrealBuildTool;

public class MixMasterQuestTarget : TargetRules
{
	public MixMasterQuestTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("MixMasterQuest");
	}
}
