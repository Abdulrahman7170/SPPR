#include "SpprApiSubsystem.h"

#include "Dom/JsonObject.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

void USpprApiSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// Alleen lokale configuratie bepaalt het adres. Een startlink mag het niet wijzigen.
	const FString Override = FPlatformMisc::GetEnvironmentVariable(TEXT("SPPR_API_URL")).TrimStartAndEnd();
	if (Override.StartsWith(TEXT("http://")) || Override.StartsWith(TEXT("https://")))
	{
		BaseUrl = Override;
		BaseUrl.RemoveFromEnd(TEXT("/"));
	}
}

void USpprApiSubsystem::ResetSession()
{
	++Revision;
	bRequestPending = false;
	bOffline = false;
	GameToken.Reset();
	Loadout = FSpprLoadout();
}

USpprApiSubsystem* USpprApiSubsystem::Get(const UObject* WorldContextObject)
{
	const UGameInstance* GI = UGameplayStatics::GetGameInstance(WorldContextObject);
	return GI ? GI->GetSubsystem<USpprApiSubsystem>() : nullptr;
}

FString USpprApiSubsystem::TokenFromCommandLine()
{
	// De Windows-launcher geeft het token buiten de commandoregel door.
	FString Token = FPlatformMisc::GetEnvironmentVariable(TEXT("SPPR_GAME_TOKEN"));
	if (Token.IsEmpty())
	{
		FString Link;
		FParse::Value(FCommandLine::Get(), TEXT("-SpprLaunch="), Link);
		if (!Link.RemoveFromStart(TEXT("coincollector://start?token=")) &&
			!Link.RemoveFromStart(TEXT("coincollector://start/?token=")))
		{
			return {};
		}
		Token = Link;
	}
	if (Token.Len() != 43) return {};
	for (TCHAR C : Token)
	{
		if (!FChar::IsAlnum(C) && C != TEXT('_') && C != TEXT('-')) return {};
	}
	return Token;
}

FSpprEffect FSpprLoadout::ActiveEffects(float ElapsedSeconds) const
{
	FSpprEffect Active;
	for (const FSpprEffect& Effect : Effects)
	{
		if (Effect.Duration > 0.f && ElapsedSeconds >= Effect.Duration) continue;
		Active.Speed *= Effect.Speed;
		Active.Jump *= Effect.Jump;
		Active.Coins *= Effect.Coins;
		Active.Radius = FMath::Max(Active.Radius, Effect.Radius);
	}
	return Active;
}

FSpprLoadout USpprApiSubsystem::ParseLoadout(const TSharedPtr<FJsonObject>& Json)
{
	FSpprLoadout L;
	if (!Json.IsValid())
	{
		return L;
	}
	Json->TryGetNumberField(TEXT("session_id"), L.SessionId);
	Json->TryGetStringField(TEXT("username"), L.Username);
	Json->TryGetStringField(TEXT("character"), L.Character);

	const TArray<TSharedPtr<FJsonValue>>* Codes = nullptr;
	if (Json->TryGetArrayField(TEXT("loadout"), Codes))
	{
		for (const TSharedPtr<FJsonValue>& V : *Codes)
		{
			L.Upgrades.Add(V->AsString());
		}
	}

	// Effecten van de boosts optellen, zodat de Blueprint ze direct kan gebruiken.
	const TArray<TSharedPtr<FJsonValue>>* Upgrades = nullptr;
	if (Json->TryGetArrayField(TEXT("upgrades"), Upgrades))
	{
		for (const TSharedPtr<FJsonValue>& V : *Upgrades)
		{
			const TSharedPtr<FJsonObject>* Up = nullptr;
			const TSharedPtr<FJsonObject>* Effect = nullptr;
			if (!V->TryGetObject(Up) || !(*Up)->TryGetObjectField(TEXT("effect"), Effect))
			{
				continue;
			}
			FSpprEffect& E = L.Effects.AddDefaulted_GetRef();
			(*Effect)->TryGetNumberField(TEXT("speed_multiplier"), E.Speed);
			(*Effect)->TryGetNumberField(TEXT("jump_multiplier"), E.Jump);
			(*Effect)->TryGetNumberField(TEXT("coin_multiplier"), E.Coins);
			(*Effect)->TryGetNumberField(TEXT("radius"), E.Radius);
			(*Effect)->TryGetNumberField(TEXT("duration_seconds"), E.Duration);
			L.BoostDurationSeconds = FMath::Max(L.BoostDurationSeconds, E.Duration);
			int32 Extra = 0;
			if ((*Effect)->TryGetNumberField(TEXT("extra_seconds"), Extra))
			{
				L.ExtraSeconds += FMath::Clamp(Extra, 0, 3540);
			}
		}
	}
	const FSpprEffect Initial = L.ActiveEffects(0.f);
	L.SpeedMultiplier = Initial.Speed;
	L.JumpMultiplier = Initial.Jump;
	L.CoinMultiplier = Initial.Coins;
	L.MagnetRadius = Initial.Radius;
	return L;
}

FString USpprApiSubsystem::ErrorFromResponse(int32 Status, const FString& Body)
{
	if (Status == 0)
	{
		return TEXT("Geen verbinding met de API. Controleer je internet (de eerste keer kan het 50 seconden duren).");
	}
	TSharedPtr<FJsonObject> Json;
	if (FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Body), Json) && Json.IsValid())
	{
		FString Detail;
		if (Json->TryGetStringField(TEXT("detail"), Detail))
		{
			return Detail; // bv. "Onbekende of verlopen code"
		}
		const TArray<TSharedPtr<FJsonValue>>* List = nullptr;
		if (Json->TryGetArrayField(TEXT("detail"), List) && List->Num() > 0)
		{
			const TSharedPtr<FJsonObject>* First = nullptr;
			if ((*List)[0]->TryGetObject(First) && (*First)->TryGetStringField(TEXT("msg"), Detail))
			{
				return Detail;
			}
		}
	}
	return FString::Printf(TEXT("De API gaf fout %d"), Status);
}
