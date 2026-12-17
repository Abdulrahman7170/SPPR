// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SpprRound.h"

#ifdef MYPROJECT_SpprRound_generated_h
#error "SpprRound.generated.h already included, missing '#pragma once' in SpprRound.h"
#endif
#define MYPROJECT_SpprRound_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class AActor;
struct FSpprLoadout;

// ********** Begin Class USpprRound ***************************************************************
#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execEndTrigger); \
	DECLARE_FUNCTION(execCoinDestroyed); \
	DECLARE_FUNCTION(execCollect); \
	DECLARE_FUNCTION(execSaveFailed); \
	DECLARE_FUNCTION(execSaved); \
	DECLARE_FUNCTION(execJoinFailed); \
	DECLARE_FUNCTION(execJoined);


struct Z_Construct_UClass_USpprRound_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_USpprRound(ETypeConstructPhase);

#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h_16_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USpprRound_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_USpprRound(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USpprRound, UTickableWorldSubsystem, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_USpprRound) \
	DECLARE_SERIALIZER(USpprRound)


#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h_16_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USpprRound(); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USpprRound(USpprRound&&) = delete; \
	USpprRound(const USpprRound&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USpprRound); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USpprRound); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(USpprRound) \
	NO_API virtual ~USpprRound();


#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h_13_PROLOG
#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h_16_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h_16_INCLASS_NO_PURE_DECLS \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h_16_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USpprRound;

// ********** End Class USpprRound *****************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
