using UnrealBuildTool;

public class Untitled : ModuleRules
{
	public Untitled(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bEnableExceptions = true;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayTasks",
			"AIModule",
			"NavigationSystem",
			"Json",
			"JsonUtilities"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Slate",
			"SlateCore",
			"UMG",
			"Niagara",
			"OnlineSubsystem",
			"OnlineSubsystemUtils"
		});

		// @trace SYS-09 联机语音与鬼的模仿：Phase-2 才接入 Voice; 雏形先留依赖位
		// 若本机未装 SDK，联机相关模块可在 DefaultEngine.ini 中禁用插件后再编译。
	}
}
