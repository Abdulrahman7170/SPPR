// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "MyProject/SpprApiSubsystem.h"
#include "Engine/GameInstance.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSpprApiSubsystem() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UGameInstanceSubsystem(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_MyProject(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_USpprApiSubsystem(ETypeConstructPhase);
MYPROJECT_API UScriptStruct* Z_Construct_UScriptStruct_FSpprLoadout(ETypeConstructPhase);
MYPROJECT_API UClass* Z_Construct_UClass_USpprApiSubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin ScriptStruct FSpprLoadout ******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FSpprLoadout_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FSpprLoadout>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FSpprLoadout); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Wat de speler voor dit potje heeft gekozen op de website. */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Wat de speler voor dit potje heeft gekozen op de website." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SessionId_MetaData[] = {
		{ "Category", "SPPR" },
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Username_MetaData[] = {
		{ "Category", "SPPR" },
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Character_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Gekozen personage, bv. \"default\", \"golden_skin\" of \"robot\". */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Gekozen personage, bv. \"default\", \"golden_skin\" of \"robot\"." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Upgrades_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Codes van de meegenomen boosts, bv. \"speed_boost\", \"magnet\". */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Codes van de meegenomen boosts, bv. \"speed_boost\", \"magnet\"." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SpeedMultiplier_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Opgetelde effecten van alle boosts (1 = normaal). */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Opgetelde effecten van alle boosts (1 = normaal)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_JumpMultiplier_MetaData[] = {
		{ "Category", "SPPR" },
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CoinMultiplier_MetaData[] = {
		{ "Category", "SPPR" },
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ExtraSeconds_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Extra seconden op de timer. */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Extra seconden op de timer." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MagnetRadius_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Straal van de muntmagneet (0 = geen magneet). */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Straal van de muntmagneet (0 = geen magneet)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BoostDurationSeconds_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Hoe lang de boosts werken (langste van alle gekozen boosts). */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Hoe lang de boosts werken (langste van alle gekozen boosts)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FSpprLoadout constinit property declarations **********************
	static const UECodeGen_Private::FIntPropertyParams NewProp_SessionId;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Username;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Character;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Upgrades_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Upgrades;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SpeedMultiplier;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_JumpMultiplier;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoinMultiplier;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ExtraSeconds;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MagnetRadius;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BoostDurationSeconds;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FSpprLoadout constinit property declarations ************************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSpprLoadout>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FSpprLoadout Property Definitions *********************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_SessionId = { "SessionId", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, SessionId), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SessionId_MetaData), NewProp_SessionId_MetaData) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Username = { "Username", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, Username), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Username_MetaData), NewProp_Username_MetaData) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Character = { "Character", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, Character), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Character_MetaData), NewProp_Character_MetaData) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Upgrades_Inner = { "Upgrades", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Upgrades = { "Upgrades", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, Upgrades), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Upgrades_MetaData), NewProp_Upgrades_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_SpeedMultiplier = { "SpeedMultiplier", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, SpeedMultiplier), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SpeedMultiplier_MetaData), NewProp_SpeedMultiplier_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_JumpMultiplier = { "JumpMultiplier", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, JumpMultiplier), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_JumpMultiplier_MetaData), NewProp_JumpMultiplier_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_CoinMultiplier = { "CoinMultiplier", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, CoinMultiplier), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CoinMultiplier_MetaData), NewProp_CoinMultiplier_MetaData) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_ExtraSeconds = { "ExtraSeconds", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, ExtraSeconds), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ExtraSeconds_MetaData), NewProp_ExtraSeconds_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_MagnetRadius = { "MagnetRadius", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, MagnetRadius), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MagnetRadius_MetaData), NewProp_MagnetRadius_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_BoostDurationSeconds = { "BoostDurationSeconds", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FSpprLoadout, BoostDurationSeconds), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BoostDurationSeconds_MetaData), NewProp_BoostDurationSeconds_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_SessionId,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Username,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Character,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Upgrades_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Upgrades,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_SpeedMultiplier,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_JumpMultiplier,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_CoinMultiplier,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ExtraSeconds,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_MagnetRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BoostDurationSeconds,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FSpprLoadout Property Definitions ***********************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_MyProject,
	nullptr,
	&NewStructOps,
	"SpprLoadout",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FSpprLoadout>(),
	alignof(FSpprLoadout),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSpprLoadout;
UScriptStruct* Z_Construct_UScriptStruct_FSpprLoadout(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FSpprLoadout.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FSpprLoadout.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSpprLoadout, (UObject*)Z_Construct_UPackage__Script_MyProject(ETypeConstructPhase::Outer), TEXT("SpprLoadout"));
		}
		return Z_Registration_Info_UScriptStruct_FSpprLoadout.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FSpprLoadout.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSpprLoadout.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FSpprLoadout.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FSpprLoadout ********************************************************

// ********** Begin Class USpprApiSubsystem Function GetLoadout ************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprApiSubsystem_GetLoadout_Statics
struct UHT_STATICS
{
	struct SpprApiSubsystem_eventGetLoadout_Parms
	{
		FSpprLoadout ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Personage + boosts van het huidige potje. Eerst Join With Code (of Join From Launch Link). */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Personage + boosts van het huidige potje. Eerst Join With Code (of Join From Launch Link)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetLoadout constinit property declarations ****************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetLoadout constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetLoadout Property Definitions ***************************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(SpprApiSubsystem_eventGetLoadout_Parms, ReturnValue), Z_Construct_UScriptStruct_FSpprLoadout, METADATA_PARAMS(0, nullptr) }; // a5e79f0e1c49d3c5e54f1ab66959ff9645b6867e
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetLoadout Property Definitions *****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprApiSubsystem, nullptr, "GetLoadout", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprApiSubsystem_eventGetLoadout_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprApiSubsystem_eventGetLoadout_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprApiSubsystem_GetLoadout(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprApiSubsystem::execGetLoadout)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FSpprLoadout*)Z_Param__Result=P_THIS->GetLoadout();
	P_NATIVE_END;
}
// ********** End Class USpprApiSubsystem Function GetLoadout **************************************

// ********** Begin Class USpprApiSubsystem Function IsJoined **************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprApiSubsystem_IsJoined_Statics
struct UHT_STATICS
{
	struct SpprApiSubsystem_eventIsJoined_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Is de speler gekoppeld (code ingevoerd of gestart via de website)? */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Is de speler gekoppeld (code ingevoerd of gestart via de website)?" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function IsJoined constinit property declarations ******************************
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((SpprApiSubsystem_eventIsJoined_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function IsJoined constinit property declarations ********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function IsJoined Property Definitions *****************************************
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SpprApiSubsystem_eventIsJoined_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function IsJoined Property Definitions *******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprApiSubsystem, nullptr, "IsJoined", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SpprApiSubsystem_eventIsJoined_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SpprApiSubsystem_eventIsJoined_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USpprApiSubsystem_IsJoined(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprApiSubsystem::execIsJoined)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsJoined();
	P_NATIVE_END;
}
// ********** End Class USpprApiSubsystem Function IsJoined ****************************************

// ********** Begin Class USpprApiSubsystem Function ResetSession **********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USpprApiSubsystem_ResetSession_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Vergeet het huidige potje (bv. terug naar het startscherm). */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Vergeet het huidige potje (bv. terug naar het startscherm)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function ResetSession constinit property declarations **************************
// ********** End Function ResetSession constinit property declarations ****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USpprApiSubsystem, nullptr, "ResetSession", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_USpprApiSubsystem_ResetSession(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USpprApiSubsystem::execResetSession)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ResetSession();
	P_NATIVE_END;
}
// ********** End Class USpprApiSubsystem Function ResetSession ************************************

// ********** Begin Class USpprApiSubsystem ********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USpprApiSubsystem_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "IncludePath", "SpprApiSubsystem.h" },
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BaseUrl_MetaData[] = {
		{ "Category", "SPPR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Adres van de API. Lokaal testen: zet op http://localhost:8000 */" },
#endif
		{ "ModuleRelativePath", "SpprApiSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Adres van de API. Lokaal testen: zet op http://localhost:8000" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class USpprApiSubsystem constinit property declarations ************************
	static const UECodeGen_Private::FStrPropertyParams NewProp_BaseUrl;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class USpprApiSubsystem constinit property declarations **************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("GetLoadout"), .Pointer = &USpprApiSubsystem::execGetLoadout },
		{ .NameUTF8 = UTF8TEXT("IsJoined"), .Pointer = &USpprApiSubsystem::execIsJoined },
		{ .NameUTF8 = UTF8TEXT("ResetSession"), .Pointer = &USpprApiSubsystem::execResetSession },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USpprApiSubsystem_GetLoadout, "GetLoadout" }, // 8d5c2c6e7b8a7f5d94ea7786ccebd53e3c1421db
		{ &Z_Construct_UFunction_USpprApiSubsystem_IsJoined, "IsJoined" }, // 7f80af2b7fa9fbb05d57ce8212da64b68ff09759
		{ &Z_Construct_UFunction_USpprApiSubsystem_ResetSession, "ResetSession" }, // be5a15fa90c6e25f229a43bd9d37b39c1f06b099
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USpprApiSubsystem>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class USpprApiSubsystem Property Definitions ***********************************
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_BaseUrl = { "BaseUrl", nullptr, (EPropertyFlags)0x0010000000000004, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(USpprApiSubsystem, BaseUrl), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BaseUrl_MetaData), NewProp_BaseUrl_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BaseUrl,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class USpprApiSubsystem Property Definitions *************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UGameInstanceSubsystem,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_MyProject,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USpprApiSubsystem,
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
static void USpprApiSubsystem_StaticRegisterNativesUSpprApiSubsystem()
{
	UClass* Class = USpprApiSubsystem::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USpprApiSubsystem;
UClass* Z_Construct_UClass_USpprApiSubsystem(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USpprApiSubsystem;
		if (!Z_Registration_Info_UClass_USpprApiSubsystem.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SpprApiSubsystem"),
				Z_Registration_Info_UClass_USpprApiSubsystem.InnerSingleton,
				USpprApiSubsystem_StaticRegisterNativesUSpprApiSubsystem,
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
		return Z_Registration_Info_UClass_USpprApiSubsystem.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USpprApiSubsystem.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USpprApiSubsystem.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USpprApiSubsystem.OuterSingleton;
}
#undef UHT_STATICS
USpprApiSubsystem::USpprApiSubsystem(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USpprApiSubsystem);
USpprApiSubsystem::~USpprApiSubsystem() {}
// ********** End Class USpprApiSubsystem **********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h__Script_MyProject_Statics
struct UHT_STATICS
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ Z_Construct_UScriptStruct_FSpprLoadout, Z_Construct_UScriptStruct_FSpprLoadout_Statics::NewStructOps, TEXT("SpprLoadout"),&Z_Registration_Info_UScriptStruct_FSpprLoadout, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSpprLoadout), 2783420174U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USpprApiSubsystem, TEXT("USpprApiSubsystem"), &Z_Registration_Info_UClass_USpprApiSubsystem, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USpprApiSubsystem), 1476046704U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Users_Jarno_Documents_GitHub_SPPR_Game_MyProject_Source_MyProject_SpprApiSubsystem_h__Script_MyProject_68330f15ebe38872b3e92f888e35fca54c43cab8{
	TEXT("/Script/MyProject"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	UHT_STATICS::ScriptStructInfo, UE_ARRAY_COUNT(UHT_STATICS::ScriptStructInfo),
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
