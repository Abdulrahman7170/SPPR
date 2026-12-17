// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SpprApiActions.h"

#ifdef MYPROJECT_SpprApiActions_generated_h
#error "SpprApiActions.generated.h already included, missing '#pragma once' in SpprApiActions.h"
#endif
#define MYPROJECT_SpprApiActions_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class UObject;
class USpprJoinWithCode;
class USpprSendScore;
struct FSpprLoadout;

// ********** Begin Class USpprJoinWithCode ********************************************************
#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_18_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execJoinFromLaunchLink); \
	DECLARE_FUNCTION(execJoinWithCode);


struct Z_Construct_UClass_USpprJoinWithCode_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_USpprJoinWithCode(ETypeConstructPhase);

#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_18_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USpprJoinWithCode_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_USpprJoinWithCode(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USpprJoinWithCode, UBlueprintAsyncActionBase, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_USpprJoinWithCode) \
	DECLARE_SERIALIZER(USpprJoinWithCode)


#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_18_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USpprJoinWithCode(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USpprJoinWithCode(USpprJoinWithCode&&) = delete; \
	USpprJoinWithCode(const USpprJoinWithCode&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USpprJoinWithCode); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USpprJoinWithCode); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USpprJoinWithCode) \
	NO_API virtual ~USpprJoinWithCode();


#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_15_PROLOG
#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_18_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_18_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_18_INCLASS_NO_PURE_DECLS \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_18_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USpprJoinWithCode;

// ********** End Class USpprJoinWithCode **********************************************************

// ********** Begin Class USpprSendScore ***********************************************************
#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_47_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execSendScore);


struct Z_Construct_UClass_USpprSendScore_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_USpprSendScore(ETypeConstructPhase);

#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_47_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USpprSendScore_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_USpprSendScore(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USpprSendScore, UBlueprintAsyncActionBase, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_USpprSendScore) \
	DECLARE_SERIALIZER(USpprSendScore)


#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_47_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USpprSendScore(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USpprSendScore(USpprSendScore&&) = delete; \
	USpprSendScore(const USpprSendScore&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USpprSendScore); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USpprSendScore); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USpprSendScore) \
	NO_API virtual ~USpprSendScore();


#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_44_PROLOG
#define FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_47_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_47_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_47_INCLASS_NO_PURE_DECLS \
	FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h_47_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USpprSendScore;

// ********** End Class USpprSendScore *************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
