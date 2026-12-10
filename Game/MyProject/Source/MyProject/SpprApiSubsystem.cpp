#include "SpprApiSubsystem.h"

#include "Dom/JsonObject.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

void USpprApiSubsystem::ResetSession()
{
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
	// Windows start de game als: MyProject.exe "coincollector://start?token=XYZ"
	const FString Cmd = FCommandLine::Get();
	const int32 Start = Cmd.Find(TEXT("token="), ESearchCase::IgnoreCase);
	if (Start == INDEX_NONE)
	{
		return FString();
	}
	FString Token = Cmd.Mid(Start + 6);
	int32 End = INDEX_NONE;
	for (const TCHAR Stop : {TEXT('&'), TEXT('"'), TEXT(' '), TEXT('/')})
	{
		const int32 Pos = Token.Find(FString(1, &Stop));
		if (Pos != INDEX_NONE && (End == INDEX_NONE || Pos < End))
		{
			End = Pos;
		}
	}
	return End == INDEX_NONE ? Token : Token.Left(End);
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
			double Num = 0.0;
			if ((*Effect)->TryGetNumberField(TEXT("speed_multiplier"), Num)) L.SpeedMultiplier *= Num;
			if ((*Effect)->TryGetNumberField(TEXT("jump_multiplier"), Num))  L.JumpMultiplier *= Num;
			if ((*Effect)->TryGetNumberField(TEXT("coin_multiplier"), Num))  L.CoinMultiplier *= Num;
			if ((*Effect)->TryGetNumberField(TEXT("extra_seconds"), Num))    L.ExtraSeconds += FMath::RoundToInt(Num);
			if ((*Effect)->TryGetNumberField(TEXT("radius"), Num))           L.MagnetRadius = FMath::Max(L.MagnetRadius, (float)Num);
			if ((*Effect)->TryGetNumberField(TEXT("duration_seconds"), Num)) L.BoostDurationSeconds = FMath::Max(L.BoostDurationSeconds, (float)Num);
		}
	}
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
