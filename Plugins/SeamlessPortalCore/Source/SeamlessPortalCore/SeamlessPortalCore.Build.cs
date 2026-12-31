// SeamlessPortalCore 插件模块构建配置

using UnrealBuildTool;

public class SeamlessPortalCore : ModuleRules
{
	public SeamlessPortalCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// 对外公共依赖：引擎基础模块
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine"
		});

		// 内部私有依赖：渲染核心与 RHI（为后续自定义投影矩阵与裁剪平面预留）
		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"RenderCore",
			"RHI"
		});
	}
}
