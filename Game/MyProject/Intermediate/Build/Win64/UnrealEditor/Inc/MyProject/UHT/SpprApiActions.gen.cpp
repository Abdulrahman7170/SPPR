// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "MyProject/SpprApiActions.h"
#include "MyProject/SpprApiSubsystem.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSpprApiActions() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UBlueprintAsyncActionBase(ETypeConstructPhase);
COREUOBJECT_API UClass* Z_Construct_UClass_UObject(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_MyProject(ETypeConstructPhase);
MYPROJECT_API UFunction* Z_Construct_UDelegateFunction_MyProject_SpprJoinResult__DelegateSignature(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_USpprJoinWithCode(ETypeConstructPhase);
MYPROJECT_API UScriptStruct* Z_Construct_UScriptStruct_FSpprLoadout(ETypeConstructPhase);
MYPROJECT_API UFunction* Z_Construct_UDelegateFunction_MyProject_SpprScoreResult__DelegateSignature(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_USpprSendScore(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_USpprJoinWithCode(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_USpprSendScore(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Delegate FSpprJoinResult *******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_MyProject_SpprJoinResult__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_MyProject_eventSpprJoinResult_Parms
	{
		FSpprLoadout Loadout;
		FString Error;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "SpprApiActions.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Loadout_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Error_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FSpprJoinResult constinit property declarations ***********************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Loadout;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Error;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FSpprJoinResult constinit property declarations *************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FSpprJoinResult Property Definitions **********************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Loadout = { "Loadout", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_MyProject_eventSpprJoinResult_Parms, Loadout), Z_Construct_UScriptStruct_FSpprLoadout, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Loadout_MetaData), NewProp_Loadout_MetaData) }; // a5e79f0e1c49d3c5e54f1ab66959ff9645b6867e
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Error = { "Error", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_MyProject_eventSpprJoinResult_Parms, Error), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Error_MetaData), NewProp_Error_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Loadout,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Error,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FSpprJoinResult Property Definitions ************************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_MyProject, nullptr, "SpprJoinResult__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_MyProject_eventSpprJoinResult_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00530000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_MyProject_eventSpprJoinResult_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_MyProject_SpprJoinResult__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FSpprJoinResult *********************************************************

// ********** Begin Delegate FSpprScoreResult ******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_MyProject_SpprScoreResult__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_MyProject_eventSpprScoreResult_Parms
	{
		int32 CoinsEarned;
		int32 CoinsBalance;
		bool NewHighscore;
		FString Error;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "SpprApiActions.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Error_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FSpprScoreResult constinit property declarations **********************
	static const UECodeGen_Private::FIntPropertyParams NewProp_CoinsEarned;
	static const UECodeGen_Private::FIntPropertyParams NewProp_CoinsBalance;
	static void NewProp_NewHighscore_SetBit(void* Obj)
	{
		((_Script_MyProject_eventSpprScoreResult_Parms*)Obj)->NewHighscore = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_NewHighscore;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Error;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FSpprScoreResult constinit property declarations ************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FSpprScoreResult Property Definitions *********************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_CoinsEarned = { "CoinsEarned", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_MyProject_eventSpprScoreResult_Parms, CoinsEarned), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_CoinsBalance = { "CoinsBalance", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_MyProject_eventSpprScoreResult_Parms, CoinsBalance), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_NewHighscore = { "NewHighscore", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(_Script_MyProject_eventSpprScoreResult_Parms), &UHT_STATICS::NewProp_NewHighscore_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Error = { "Error", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_MyProject_eventSpprScoreResult_Parms, Error), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Error_MetaData), NewProp_Error_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_CoinsEarned,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_CoinsBalance,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_NewHighscore,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Error,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FSpprScoreResult Property Definitions ***********************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_MyProject, nullptr, "SpprScoreResult__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_MyProject_eventSpprScoreResult_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_MyProject_eventSpprScoreResult_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_MyProject_SpprScoreResult__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FSpprScoreResult ********************************************************

// ********** Begin Class USpprJoinWithCode Function JoinFromLaunchLink ****************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprJoinWithCode_JoinFromLaunchLink_Statics
struct UHT_STATICS
{
	struct SpprJoinWithCode_eventJoinFromLaunchLink_Parms
	{
		UObject* WorldContextObject;
		USpprJoinWithCode* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintInternalUseOnly", "true" },
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Gebruikt de startlink van de website (coincollector://...). Geen link? Dan gaat hij naar Failed: toon dan het code-scherm. */" },
#endif
		{ "ModuleRelativePath", "SpprApiActions.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Gebruikt de startlink van de website (coincollector://...). Geen link? Dan gaat hij naar Failed: toon dan het code-scherm." },
#endif
		{ "WorldContext", "WorldContextObject" },
	};
#endif // WITH_METADATA

// ********** Begin Function JoinFromLaunchLink constinit property declarations ********************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContextObject;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function JoinFromLaunchLink constinit property declarations **********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function JoinFromLaunchLink Property Definitions *******************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_WorldContextObject = { "WorldContextObject", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprJoinWithCode_eventJoinFromLaunchLink_Parms, WorldContextObject), Z_Construct_UClass_UObject, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprJoinWithCode_eventJoinFromLaunchLink_Parms, ReturnValue), Z_Construct_UClass_USpprJoinWithCode, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_WorldContextObject,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function JoinFromLaunchLink Property Definitions *********************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprJoinWithCode, nullptr, "JoinFromLaunchLink", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprJoinWithCode_eventJoinFromLaunchLink_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprJoinWithCode_eventJoinFromLaunchLink_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprJoinWithCode_JoinFromLaunchLink(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprJoinWithCode::execJoinFromLaunchLink)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContextObject);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(USpprJoinWithCode**)Z_Param__Result=USpprJoinWithCode::JoinFromLaunchLink(Z_Param_WorldContextObject);
	P_NATIVE_END;
}
// ********** End Class USpprJoinWithCode Function JoinFromLaunchLink ******************************

// ********** Begin Class USpprJoinWithCode Function JoinWithCode **********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprJoinWithCode_JoinWithCode_Statics
struct UHT_STATICS
{
	struct SpprJoinWithCode_eventJoinWithCode_Parms
	{
		UObject* WorldContextObject;
		FString Code;
		USpprJoinWithCode* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintInternalUseOnly", "true" },
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Typ de code in die de website laat zien na \"Speel\". */" },
#endif
		{ "ModuleRelativePath", "SpprApiActions.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Typ de code in die de website laat zien na \"Speel\"." },
#endif
		{ "WorldContext", "WorldContextObject" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Code_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function JoinWithCode constinit property declarations **************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContextObject;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Code;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function JoinWithCode constinit property declarations ****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function JoinWithCode Property Definitions *************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_WorldContextObject = { "WorldContextObject", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprJoinWithCode_eventJoinWithCode_Parms, WorldContextObject), Z_Construct_UClass_UObject, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Code = { "Code", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(SpprJoinWithCode_eventJoinWithCode_Parms, Code), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Code_MetaData), NewProp_Code_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprJoinWithCode_eventJoinWithCode_Parms, ReturnValue), Z_Construct_UClass_USpprJoinWithCode, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_WorldContextObject,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Code,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function JoinWithCode Property Definitions ***************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprJoinWithCode, nullptr, "JoinWithCode", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprJoinWithCode_eventJoinWithCode_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprJoinWithCode_eventJoinWithCode_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprJoinWithCode_JoinWithCode(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprJoinWithCode::execJoinWithCode)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContextObject);
	P_GET_PROPERTY(FStrProperty,Z_Param_Code);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(USpprJoinWithCode**)Z_Param__Result=USpprJoinWithCode::JoinWithCode(Z_Param_WorldContextObject,Z_Param_Code);
	P_NATIVE_END;
}
// ********** End Class USpprJoinWithCode Function JoinWithCode ************************************

// ********** Begin Class USpprJoinWithCode ********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USpprJoinWithCode_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Koppelt de game aan de speler met de code van 6 tekens van de website. */" },
#endif
		{ "IncludePath", "SpprApiActions.h" },
		{ "ModuleRelativePath", "SpprApiActions.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Koppelt de game aan de speler met de code van 6 tekens van de website." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Success_MetaData[] = {
		{ "ModuleRelativePath", "SpprApiActions.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Failed_MetaData[] = {
		{ "ModuleRelativePath", "SpprApiActions.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class USpprJoinWithCode constinit property declarations ************************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_Success;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_Failed;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class USpprJoinWithCode constinit property declarations **************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("JoinFromLaunchLink"), .Pointer = &USpprJoinWithCode::execJoinFromLaunchLink },
		{ .NameUTF8 = UTF8TEXT("JoinWithCode"), .Pointer = &USpprJoinWithCode::execJoinWithCode },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USpprJoinWithCode_JoinFromLaunchLink, "JoinFromLaunchLink" }, // baa8cdb678e0593f656b5b20de196d1024459b91
		{ &Z_Construct_UFunction_USpprJoinWithCode_JoinWithCode, "JoinWithCode" }, // d2ebcac67ec00caa2ac086a2b7f7cb345a2bd7d2
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USpprJoinWithCode>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class USpprJoinWithCode Property Definitions ***********************************
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_Success = { "Success", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(USpprJoinWithCode, Success), Z_Construct_UDelegateFunction_MyProject_SpprJoinResult__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Success_MetaData), NewProp_Success_MetaData) }; // 943cc1fc0664d4af8423d2db6d2e2709396943e4
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_Failed = { "Failed", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(USpprJoinWithCode, Failed), Z_Construct_UDelegateFunction_MyProject_SpprJoinResult__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Failed_MetaData), NewProp_Failed_MetaData) }; // 943cc1fc0664d4af8423d2db6d2e2709396943e4
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Success,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Failed,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class USpprJoinWithCode Property Definitions *************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UBlueprintAsyncActionBase,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_MyProject,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USpprJoinWithCode,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x009000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void USpprJoinWithCode_StaticRegisterNativesUSpprJoinWithCode()
{
	UClass* Class = USpprJoinWithCode::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USpprJoinWithCode;
UClass* Z_Construct_UClass_USpprJoinWithCode(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USpprJoinWithCode;
		if (!Z_Registration_Info_UClass_USpprJoinWithCode.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SpprJoinWithCode"),
				Z_Registration_Info_UClass_USpprJoinWithCode.InnerSingleton,
				USpprJoinWithCode_StaticRegisterNativesUSpprJoinWithCode,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_USpprJoinWithCode.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USpprJoinWithCode.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USpprJoinWithCode.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USpprJoinWithCode.OuterSingleton;
}
#undef UHT_STATICS
USpprJoinWithCode::USpprJoinWithCode(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USpprJoinWithCode);
USpprJoinWithCode::~USpprJoinWithCode() {}
// ********** End Class USpprJoinWithCode **********************************************************

// ********** Begin Class USpprSendScore Function SendScore ****************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprSendScore_SendScore_Statics
struct UHT_STATICS
{
	struct SpprSendScore_eventSendScore_Parms
	{
		UObject* WorldContextObject;
		int32 Score;
		int32 Coins;
		int32 GoldenCoins;
		int32 Level;
		int32 DurationSeconds;
		USpprSendScore* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "AdvancedDisplay", "DurationSeconds" },
		{ "BlueprintInternalUseOnly", "true" },
		{ "Category", "SPPR" },
		{ "CPP_Default_DurationSeconds", "0" },
		{ "CPP_Default_GoldenCoins", "0" },
		{ "CPP_Default_Level", "1" },
		{ "ModuleRelativePath", "SpprApiActions.h" },
		{ "WorldContext", "WorldContextObject" },
	};
#endif // WITH_METADATA

// ********** Begin Function SendScore constinit property declarations *****************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContextObject;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Score;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Coins;
	static const UECodeGen_Private::FIntPropertyParams NewProp_GoldenCoins;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Level;
	static const UECodeGen_Private::FIntPropertyParams NewProp_DurationSeconds;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SendScore constinit property declarations *******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SendScore Property Definitions ****************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_WorldContextObject = { "WorldContextObject", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprSendScore_eventSendScore_Parms, WorldContextObject), Z_Construct_UClass_UObject, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Score = { "Score", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SpprSendScore_eventSendScore_Parms, Score), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Coins = { "Coins", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SpprSendScore_eventSendScore_Parms, Coins), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_GoldenCoins = { "GoldenCoins", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SpprSendScore_eventSendScore_Parms, GoldenCoins), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Level = { "Level", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SpprSendScore_eventSendScore_Parms, Level), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_DurationSeconds = { "DurationSeconds", nullptr, (EPropertyFlags)0x0010040000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SpprSendScore_eventSendScore_Parms, DurationSeconds), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprSendScore_eventSendScore_Parms, ReturnValue), Z_Construct_UClass_USpprSendScore, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_WorldContextObject,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Score,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Coins,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_GoldenCoins,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Level,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_DurationSeconds,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SendScore Property Definitions ******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprSendScore, nullptr, "SendScore", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprSendScore_eventSendScore_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprSendScore_eventSendScore_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprSendScore_SendScore(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprSendScore::execSendScore)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContextObject);
	P_GET_PROPERTY(FIntProperty,Z_Param_Score);
	P_GET_PROPERTY(FIntProperty,Z_Param_Coins);
	P_GET_PROPERTY(FIntProperty,Z_Param_GoldenCoins);
	P_GET_PROPERTY(FIntProperty,Z_Param_Level);
	P_GET_PROPERTY(FIntProperty,Z_Param_DurationSeconds);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(USpprSendScore**)Z_Param__Result=USpprSendScore::SendScore(Z_Param_WorldContextObject,Z_Param_Score,Z_Param_Coins,Z_Param_GoldenCoins,Z_Param_Level,Z_Param_DurationSeconds);
	P_NATIVE_END;
}
// ********** End Class USpprSendScore Function SendScore ******************************************

// ********** Begin Class USpprSendScore ***********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USpprSendScore_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Stuurt de eindscore naar de API. De coins komen dan op het account van de speler. */" },
#endif
		{ "IncludePath", "SpprApiActions.h" },
		{ "ModuleRelativePath", "SpprApiActions.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Stuurt de eindscore naar de API. De coins komen dan op het account van de speler." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Success_MetaData[] = {
		{ "ModuleRelativePath", "SpprApiActions.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Failed_MetaData[] = {
		{ "ModuleRelativePath", "SpprApiActions.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class USpprSendScore constinit property declarations ***************************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_Success;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_Failed;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class USpprSendScore constinit property declarations *****************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("SendScore"), .Pointer = &USpprSendScore::execSendScore },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USpprSendScore_SendScore, "SendScore" }, // a3baece0c674a93597bfeea92f4ec9fff180c270
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USpprSendScore>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class USpprSendScore Property Definitions **************************************
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_Success = { "Success", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(USpprSendScore, Success), Z_Construct_UDelegateFunction_MyProject_SpprScoreResult__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Success_MetaData), NewProp_Success_MetaData) }; // 135c20921161497ff1aa402598af8ea589add343
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_Failed = { "Failed", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(USpprSendScore, Failed), Z_Construct_UDelegateFunction_MyProject_SpprScoreResult__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Failed_MetaData), NewProp_Failed_MetaData) }; // 135c20921161497ff1aa402598af8ea589add343
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Success,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Failed,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class USpprSendScore Property Definitions ****************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UBlueprintAsyncActionBase,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_MyProject,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USpprSendScore,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x009000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void USpprSendScore_StaticRegisterNativesUSpprSendScore()
{
	UClass* Class = USpprSendScore::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USpprSendScore;
UClass* Z_Construct_UClass_USpprSendScore(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USpprSendScore;
		if (!Z_Registration_Info_UClass_USpprSendScore.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SpprSendScore"),
				Z_Registration_Info_UClass_USpprSendScore.InnerSingleton,
				USpprSendScore_StaticRegisterNativesUSpprSendScore,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_USpprSendScore.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USpprSendScore.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USpprSendScore.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USpprSendScore.OuterSingleton;
}
#undef UHT_STATICS
USpprSendScore::USpprSendScore(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USpprSendScore);
USpprSendScore::~USpprSendScore() {}
// ********** End Class USpprSendScore *************************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h__Script_MyProject_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USpprJoinWithCode, TEXT("USpprJoinWithCode"), &Z_Registration_Info_UClass_USpprJoinWithCode, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USpprJoinWithCode), 1474676507U) },
		{ Z_Construct_UClass_USpprSendScore, TEXT("USpprSendScore"), &Z_Registration_Info_UClass_USpprSendScore, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USpprSendScore), 4236325639U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiActions_h__Script_MyProject_18e874d373581357cac441804a81c4963d59a5f4{
	TEXT("/Script/MyProject"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
