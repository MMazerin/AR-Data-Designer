using UnrealBuildTool;
public class MMARData : ModuleRules
{
    public MMARData(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] {"Core","CoreUObject","Engine","ProceduralMeshComponent","Text3D"});
    }
}
