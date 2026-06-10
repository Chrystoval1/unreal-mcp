// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UnrealMCP : ModuleRules
{
	public UnrealMCP(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		// Use IWYUSupport instead of the deprecated bEnforceIWYU in UE5.5
		IWYUSupport = IWYUSupport.Full;

		PublicIncludePaths.AddRange(
			new string[] {
				// ... add public include paths required here ...
			}
		);
		
		PrivateIncludePaths.AddRange(
			new string[] {
				// ... add other private include paths required here ...
			}
		);
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore",
				"Networking",
				"Sockets",
				"HTTP",
				"Json",
				"JsonUtilities",
				"DeveloperSettings",
				"EngineSettings",
			"EnhancedInput"
			}
		);
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"UnrealEd",
				"EditorScriptingUtilities",
				"EditorSubsystem",
				"Slate",
				"SlateCore",
				"UMG",
				"Kismet",
				"KismetCompiler",
				"BlueprintGraph",
				"Projects",
				"AssetRegistry",
				"AssetTools",
				"LevelSequence",
				"MovieScene",
				"MovieSceneTracks",
				"MovieSceneTools",
				"AIModule",
				"GameplayTasks",
				"Niagara",
				"NavigationSystem",
				"GameplayTags",
				"CinematicCamera",
				"Landscape",
				"Foliage",
				"DataLayerEditor"
			}
		);
		
		if (Target.bBuildEditor == true)
		{
			PrivateDependencyModuleNames.AddRange(
				new string[]
				{
					"PropertyEditor",      // For widget property editing
					"ToolMenus",           // For editor UI
					"BlueprintEditorLibrary", // For Blueprint utilities
					"UMGEditor",          // For WidgetBlueprint.h and other UMG editor functionality
					"MaterialEditor",     // For MaterialEditingLibrary
					"UATHelper",          // For IUATHelperModule (package_project / BuildCookRun)
					"AnimGraph",          // For AnimBlueprint state-machine graph node authoring
					"AnimGraphRuntime",   // For runtime anim node structs (FAnimNode_SequencePlayer)
					"GameProjectGeneration", // For GameProjectUtils::AddCodeToProject (create_cpp_class)
					"WebBrowser"          // For SWebBrowser (in-editor chat panel web view)
				}
			);
		}
		
		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
				// ... add any modules that your module loads dynamically here ...
			}
		);
	}
} 
