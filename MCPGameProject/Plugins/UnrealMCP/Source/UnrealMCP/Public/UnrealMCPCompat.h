#pragma once

// =============================================================================
// UnrealMCP cross-version / editor compatibility layer.
//
// Backlog P2:
//   - "Add stronger WITH_EDITOR guards"            (L644)
//   - "Add compatibility layer for multiple Unreal versions where possible" (L650)
//
// The UnrealMCP module is an *Editor* module (see UnrealMCP.uplugin -> Type: Editor)
// and is only ever loaded in editor builds, so WITH_EDITOR is always true while it
// runs. Editor-only globals (GEditor, GUnrealEd) are additionally null-checked at
// every use site. This header centralizes those assumptions and the engine-version
// shims so individual command handlers stay version-agnostic.
// =============================================================================

#include "CoreMinimal.h"
#include "Runtime/Launch/Resources/Version.h"

// Hard guarantee: this module must never be compiled into a non-editor target.
#if !WITH_EDITOR
	#error "UnrealMCP is an editor-only module and must not be built without WITH_EDITOR."
#endif

// Convenience version comparison: UE_MCP_VERSION_AT_LEAST(5, 5)
#define UE_MCP_VERSION_AT_LEAST(Major, Minor) \
	((ENGINE_MAJOR_VERSION > (Major)) || (ENGINE_MAJOR_VERSION == (Major) && ENGINE_MINOR_VERSION >= (Minor)))

#define UE_MCP_VERSION_BEFORE(Major, Minor) (!UE_MCP_VERSION_AT_LEAST(Major, Minor))

// Reported by the capability/version introspection so clients can branch on the host engine.
#define UE_MCP_ENGINE_VERSION_STRING \
	TEXT(PREPROCESSOR_TO_STRING(ENGINE_MAJOR_VERSION) "." PREPROCESSOR_TO_STRING(ENGINE_MINOR_VERSION) "." PREPROCESSOR_TO_STRING(ENGINE_PATCH_VERSION))

// Plugin schema/version (kept in sync with Python tools/versioning.py).
#define UE_MCP_PLUGIN_VERSION TEXT("1.0.0")
#define UE_MCP_SCHEMA_VERSION TEXT("1.0")
