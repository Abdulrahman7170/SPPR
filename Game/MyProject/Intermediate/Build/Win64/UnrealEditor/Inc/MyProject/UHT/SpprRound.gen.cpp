// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "MyProject/SpprRound.h"
#include "MyProject/SpprApiSubsystem.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSpprRound() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UTickableWorldSubsystem(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_AActor(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_MyProject(ETypeConstructPhase);
MYPROJECT_API UScriptStruct* Z_Construct_UScriptStruct_FSpprLoadout(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_USpprRound(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_USpprApiSubsystem(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_ASpprArenaMode(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_USpprRound(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class USpprRound Function CoinDestroyed ****************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprRound_CoinDestroyed_Statics
struct UHT_STATICS
{
	struct SpprRound_eventCoinDestroyed_Parms
	{
		AActor* Pickup;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "SpprRound.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function CoinDestroyed constinit property declarations *************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Pickup;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function CoinDestroyed constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function CoinDestroyed Property Definitions ************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Pickup = { "Pickup", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventCoinDestroyed_Parms, Pickup), Z_Construct_UClass_AActor, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Pickup,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function CoinDestroyed Property Definitions **************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprRound, nullptr, "CoinDestroyed", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprRound_eventCoinDestroyed_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00040401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprRound_eventCoinDestroyed_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprRound_CoinDestroyed(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprRound::execCoinDestroyed)
{
	P_GET_OBJECT(AActor,Z_Param_Pickup);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->CoinDestroyed(Z_Param_Pickup);
	P_NATIVE_END;
}
// ********** End Class USpprRound Function CoinDestroyed ******************************************

// ********** Begin Class USpprRound Function Collect **********************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprRound_Collect_Statics
struct UHT_STATICS
{
	struct SpprRound_eventCollect_Parms
	{
		AActor* Pickup;
		AActor* Other;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "SpprRound.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function Collect constinit property declarations *******************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Pickup;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Other;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Collect constinit property declarations *********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Collect Property Definitions ******************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Pickup = { "Pickup", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventCollect_Parms, Pickup), Z_Construct_UClass_AActor, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Other = { "Other", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventCollect_Parms, Other), Z_Construct_UClass_AActor, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Pickup,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Other,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function Collect Property Definitions ********************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprRound, nullptr, "Collect", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprRound_eventCollect_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00040401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprRound_eventCollect_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprRound_Collect(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprRound::execCollect)
{
	P_GET_OBJECT(AActor,Z_Param_Pickup);
	P_GET_OBJECT(AActor,Z_Param_Other);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Collect(Z_Param_Pickup,Z_Param_Other);
	P_NATIVE_END;
}
// ********** End Class USpprRound Function Collect ************************************************

// ********** Begin Class USpprRound Function EndTrigger *******************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprRound_EndTrigger_Statics
struct UHT_STATICS
{
	struct SpprRound_eventEndTrigger_Parms
	{
		AActor* Trigger;
		AActor* Other;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "SpprRound.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function EndTrigger constinit property declarations ****************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Trigger;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Other;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function EndTrigger constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function EndTrigger Property Definitions ***************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Trigger = { "Trigger", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventEndTrigger_Parms, Trigger), Z_Construct_UClass_AActor, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Other = { "Other", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventEndTrigger_Parms, Other), Z_Construct_UClass_AActor, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Trigger,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Other,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function EndTrigger Property Definitions *****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprRound, nullptr, "EndTrigger", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprRound_eventEndTrigger_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00040401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprRound_eventEndTrigger_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprRound_EndTrigger(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprRound::execEndTrigger)
{
	P_GET_OBJECT(AActor,Z_Param_Trigger);
	P_GET_OBJECT(AActor,Z_Param_Other);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->EndTrigger(Z_Param_Trigger,Z_Param_Other);
	P_NATIVE_END;
}
// ********** End Class USpprRound Function EndTrigger *********************************************

// ********** Begin Class USpprRound Function Joined ***********************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprRound_Joined_Statics
struct UHT_STATICS
{
	struct SpprRound_eventJoined_Parms
	{
		FSpprLoadout Loadout;
		FString Error;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "SpprRound.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Loadout_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Error_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function Joined constinit property declarations ********************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Loadout;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Error;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Joined constinit property declarations **********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Joined Property Definitions *******************************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Loadout = { "Loadout", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventJoined_Parms, Loadout), Z_Construct_UScriptStruct_FSpprLoadout, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Loadout_MetaData), NewProp_Loadout_MetaData) }; // a5e79f0e1c49d3c5e54f1ab66959ff9645b6867e
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Error = { "Error", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventJoined_Parms, Error), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Error_MetaData), NewProp_Error_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Loadout,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Error,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function Joined Property Definitions *********************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprRound, nullptr, "Joined", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprRound_eventJoined_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00440401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprRound_eventJoined_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprRound_Joined(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprRound::execJoined)
{
	P_GET_STRUCT_REF(FSpprLoadout,Z_Param_Out_Loadout);
	P_GET_PROPERTY(FStrProperty,Z_Param_Error);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Joined(Z_Param_Out_Loadout,Z_Param_Error);
	P_NATIVE_END;
}
// ********** End Class USpprRound Function Joined *************************************************

// ********** Begin Class USpprRound Function JoinFailed *******************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprRound_JoinFailed_Statics
struct UHT_STATICS
{
	struct SpprRound_eventJoinFailed_Parms
	{
		FSpprLoadout Loadout;
		FString Error;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "SpprRound.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Loadout_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Error_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function JoinFailed constinit property declarations ****************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Loadout;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Error;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function JoinFailed constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function JoinFailed Property Definitions ***************************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Loadout = { "Loadout", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventJoinFailed_Parms, Loadout), Z_Construct_UScriptStruct_FSpprLoadout, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Loadout_MetaData), NewProp_Loadout_MetaData) }; // a5e79f0e1c49d3c5e54f1ab66959ff9645b6867e
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Error = { "Error", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventJoinFailed_Parms, Error), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Error_MetaData), NewProp_Error_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Loadout,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Error,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function JoinFailed Property Definitions *****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprRound, nullptr, "JoinFailed", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprRound_eventJoinFailed_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00440401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprRound_eventJoinFailed_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprRound_JoinFailed(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprRound::execJoinFailed)
{
	P_GET_STRUCT_REF(FSpprLoadout,Z_Param_Out_Loadout);
	P_GET_PROPERTY(FStrProperty,Z_Param_Error);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->JoinFailed(Z_Param_Out_Loadout,Z_Param_Error);
	P_NATIVE_END;
}
// ********** End Class USpprRound Function JoinFailed *********************************************

// ********** Begin Class USpprRound Function Saved ************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprRound_Saved_Statics
struct UHT_STATICS
{
	struct SpprRound_eventSaved_Parms
	{
		int32 Earned;
		int32 Balance;
		bool bBest;
		FString Error;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "SpprRound.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Error_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function Saved constinit property declarations *********************************
	static const UECodeGen_Private::FIntPropertyParams NewProp_Earned;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Balance;
	static void NewProp_bBest_SetBit(void* Obj)
	{
		((SpprRound_eventSaved_Parms*)Obj)->bBest = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bBest;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Error;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Saved constinit property declarations ***********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Saved Property Definitions ********************************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Earned = { "Earned", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventSaved_Parms, Earned), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Balance = { "Balance", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventSaved_Parms, Balance), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_bBest = { "bBest", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SpprRound_eventSaved_Parms), &UHT_STATICS::NewProp_bBest_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Error = { "Error", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventSaved_Parms, Error), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Error_MetaData), NewProp_Error_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Earned,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Balance,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_bBest,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Error,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function Saved Property Definitions **********************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprRound, nullptr, "Saved", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprRound_eventSaved_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00040401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprRound_eventSaved_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprRound_Saved(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprRound::execSaved)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_Earned);
	P_GET_PROPERTY(FIntProperty,Z_Param_Balance);
	P_GET_UBOOL(Z_Param_bBest);
	P_GET_PROPERTY(FStrProperty,Z_Param_Error);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Saved(Z_Param_Earned,Z_Param_Balance,Z_Param_bBest,Z_Param_Error);
	P_NATIVE_END;
}
// ********** End Class USpprRound Function Saved **************************************************

// ********** Begin Class USpprRound Function SaveFailed *******************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprRound_SaveFailed_Statics
struct UHT_STATICS
{
	struct SpprRound_eventSaveFailed_Parms
	{
		int32 Earned;
		int32 Balance;
		bool bBest;
		FString Error;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "SpprRound.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Error_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function SaveFailed constinit property declarations ****************************
	static const UECodeGen_Private::FIntPropertyParams NewProp_Earned;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Balance;
	static void NewProp_bBest_SetBit(void* Obj)
	{
		((SpprRound_eventSaveFailed_Parms*)Obj)->bBest = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bBest;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Error;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SaveFailed constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SaveFailed Property Definitions ***************************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Earned = { "Earned", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventSaveFailed_Parms, Earned), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Balance = { "Balance", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventSaveFailed_Parms, Balance), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_bBest = { "bBest", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SpprRound_eventSaveFailed_Parms), &UHT_STATICS::NewProp_bBest_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Error = { "Error", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(SpprRound_eventSaveFailed_Parms, Error), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Error_MetaData), NewProp_Error_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Earned,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Balance,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_bBest,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Error,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SaveFailed Property Definitions *****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprRound, nullptr, "SaveFailed", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprRound_eventSaveFailed_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00040401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprRound_eventSaveFailed_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprRound_SaveFailed(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprRound::execSaveFailed)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_Earned);
	P_GET_PROPERTY(FIntProperty,Z_Param_Balance);
	P_GET_UBOOL(Z_Param_bBest);
	P_GET_PROPERTY(FStrProperty,Z_Param_Error);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SaveFailed(Z_Param_Earned,Z_Param_Balance,Z_Param_bBest,Z_Param_Error);
	P_NATIVE_END;
}
// ********** End Class USpprRound Function SaveFailed *********************************************

// ********** Begin Class USpprRound ***************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USpprRound_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Draait in MainMenu, Main en de los te bouwen arena. Het token blijft in de GameInstance. */" },
#endif
		{ "IncludePath", "SpprRound.h" },
		{ "ModuleRelativePath", "SpprRound.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Draait in MainMenu, Main en de los te bouwen arena. Het token blijft in de GameInstance." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Api_MetaData[] = {
		{ "ModuleRelativePath", "SpprRound.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Arena_MetaData[] = {
		{ "ModuleRelativePath", "SpprRound.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class USpprRound constinit property declarations *******************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Api;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Arena;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class USpprRound constinit property declarations *********************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("CoinDestroyed"), .Pointer = &USpprRound::execCoinDestroyed },
		{ .NameUTF8 = UTF8TEXT("Collect"), .Pointer = &USpprRound::execCollect },
		{ .NameUTF8 = UTF8TEXT("EndTrigger"), .Pointer = &USpprRound::execEndTrigger },
		{ .NameUTF8 = UTF8TEXT("Joined"), .Pointer = &USpprRound::execJoined },
		{ .NameUTF8 = UTF8TEXT("JoinFailed"), .Pointer = &USpprRound::execJoinFailed },
		{ .NameUTF8 = UTF8TEXT("Saved"), .Pointer = &USpprRound::execSaved },
		{ .NameUTF8 = UTF8TEXT("SaveFailed"), .Pointer = &USpprRound::execSaveFailed },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USpprRound_CoinDestroyed, "CoinDestroyed" }, // 7a68512ce5d8734b3088baaeb26a51fdc6a72963
		{ &Z_Construct_UFunction_USpprRound_Collect, "Collect" }, // cea2444f03f15a2a3ef80cad5a24246f54a6a896
		{ &Z_Construct_UFunction_USpprRound_EndTrigger, "EndTrigger" }, // 40d351b983eac764041c2cdf42025e6fdea66904
		{ &Z_Construct_UFunction_USpprRound_Joined, "Joined" }, // 4fe6a0c8531eb89efbde02cd571d8f420359be9f
		{ &Z_Construct_UFunction_USpprRound_JoinFailed, "JoinFailed" }, // 2aad40964874d0a4f53d1a98e573793c430a3b60
		{ &Z_Construct_UFunction_USpprRound_Saved, "Saved" }, // 67226d3be3ac0961a4cf06d064cdee10576180c4
		{ &Z_Construct_UFunction_USpprRound_SaveFailed, "SaveFailed" }, // 79a9a55024a924f00eae5fd5efcc525c4db8dbce
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USpprRound>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class USpprRound Property Definitions ******************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Api = { "Api", nullptr, (EPropertyFlags)0x0144000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, STRUCT_OFFSET(USpprRound, Api), Z_Construct_UClass_USpprApiSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Api_MetaData), NewProp_Api_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Arena = { "Arena", nullptr, (EPropertyFlags)0x0144000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, STRUCT_OFFSET(USpprRound, Arena), Z_Construct_UClass_ASpprArenaMode, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Arena_MetaData), NewProp_Arena_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Api,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Arena,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class USpprRound Property Definitions ********************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UTickableWorldSubsystem,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_MyProject,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USpprRound,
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
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void USpprRound_StaticRegisterNativesUSpprRound()
{
	UClass* Class = USpprRound::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USpprRound;
UClass* Z_Construct_UClass_USpprRound(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USpprRound;
		if (!Z_Registration_Info_UClass_USpprRound.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SpprRound"),
				Z_Registration_Info_UClass_USpprRound.InnerSingleton,
				USpprRound_StaticRegisterNativesUSpprRound,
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
		return Z_Registration_Info_UClass_USpprRound.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USpprRound.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USpprRound.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USpprRound.OuterSingleton;
}
#undef UHT_STATICS
USpprRound::USpprRound() {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USpprRound);
USpprRound::~USpprRound() {}
// ********** End Class USpprRound *****************************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h__Script_MyProject_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USpprRound, TEXT("USpprRound"), &Z_Registration_Info_UClass_USpprRound, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USpprRound), 806153119U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprRound_h__Script_MyProject_d488b83385f39e78ce3f523465317743bc00eb66{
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
