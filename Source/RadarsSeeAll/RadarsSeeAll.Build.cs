using UnrealBuildTool;

public class RadarsSeeAll : ModuleRules
{
	public RadarsSeeAll(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = false;

		PublicDependencyModuleNames.AddRange(new[] {
			"Core",
			"CoreUObject",
			"Engine",
			"FactoryGame",
			"SML"
		});
	}
}
