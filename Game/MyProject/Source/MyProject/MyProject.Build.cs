using UnrealBuildTool;

// SPPR Coin Collector: koppeling met de online API (https://sppr-api.onrender.com).
// Alleen nodig voor de bestanden Sppr*.h/.cpp; de rest van de game blijft Blueprint.
public class MyProject : ModuleRules
{
	public MyProject(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "HTTP" });
		PrivateDependencyModuleNames.AddRange(new string[] { "Json", "InputCore", "Slate", "SlateCore", "UMG" });
	}
}
