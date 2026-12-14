// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SpprApiSubsystem.h"

#ifdef MYPROJECT_SpprApiSubsystem_generated_h
#error "SpprApiSubsystem.generated.h already included, missing '#pragma once' in SpprApiSubsystem.h"
#endif
#define MYPROJECT_SpprApiSubsystem_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
struct FSpprLoadout;

// ********** Begin ScriptStruct FSpprLoadout ******************************************************
struct Z_Construct_UScriptStruct_FSpprLoadout_Statics;
MYPROJECT_API UScriptStruct* Z_Construct_UScriptStruct_FSpprLoadout(ETypeConstructPhase);

#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h_15_GENERATED_BODY \
	friend struct ::Z_Construct_UScriptStruct_FSpprLoadout_Statics; \
	UE_NODEBUG static UScriptStruct* StaticStruct() { return Z_Construct_UScriptStruct_FSpprLoadout(ETypeConstructPhase::Inner); }


struct FSpprLoadout;
// ********** End ScriptStruct FSpprLoadout ********************************************************

// ********** Begin Class USpprApiSubsystem ********************************************************
#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h_39_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execResetSession); \
	DECLARE_FUNCTION(execGetLoadout); \
	DECLARE_FUNCTION(execIsJoined);


struct Z_Construct_UClass_USpprApiSubsystem_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_USpprApiSubsystem(ETypeConstructPhase);

#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h_39_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USpprApiSubsystem_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_USpprApiSubsystem(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USpprApiSubsystem, UGameInstanceSubsystem, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_USpprApiSubsystem) \
	DECLARE_SERIALIZER(USpprApiSubsystem)


#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h_39_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USpprApiSubsystem(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USpprApiSubsystem(USpprApiSubsystem&&) = delete; \
	USpprApiSubsystem(const USpprApiSubsystem&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USpprApiSubsystem); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USpprApiSubsystem); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USpprApiSubsystem) \
	NO_API virtual ~USpprApiSubsystem();


#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h_36_PROLOG
#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h_39_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h_39_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h_39_INCLASS_NO_PURE_DECLS \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h_39_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USpprApiSubsystem;

// ********** End Class USpprApiSubsystem **********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
