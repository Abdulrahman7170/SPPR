// SPPR Coin Collector - koppeling met de online API.
// Onthoudt wie er speelt (game-token) en wat de speler heeft meegenomen (personage + boosts).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SpprApiSubsystem.generated.h"

class FJsonObject;

struct FSpprEffect
{
	float Speed = 1.f;
	float Jump = 1.f;
	float Coins = 1.f;
	float Radius = 0.f;
	float Duration = 0.f;
};

/** Wat de speler voor dit potje heeft gekozen op de website. */
USTRUCT(BlueprintType)
struct FSpprLoadout
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "SPPR") int32 SessionId = 0;
	UPROPERTY(BlueprintReadOnly, Category = "SPPR") FString Username;
	/** Gekozen personage, bv. "default", "golden_skin" of "robot". */
	UPROPERTY(BlueprintReadOnly, Category = "SPPR") FString Character;
	/** Codes van de meegenomen boosts, bv. "speed_boost", "magnet". */
	UPROPERTY(BlueprintReadOnly, Category = "SPPR") TArray<FString> Upgrades;

	/** Opgetelde effecten van alle boosts (1 = normaal). */
	UPROPERTY(BlueprintReadOnly, Category = "SPPR") float SpeedMultiplier = 1.f;
	UPROPERTY(BlueprintReadOnly, Category = "SPPR") float JumpMultiplier = 1.f;
	UPROPERTY(BlueprintReadOnly, Category = "SPPR") float CoinMultiplier = 1.f;
	/** Extra seconden op de timer. */
	UPROPERTY(BlueprintReadOnly, Category = "SPPR") int32 ExtraSeconds = 0;
	/** Straal van de muntmagneet (0 = geen magneet). */
	UPROPERTY(BlueprintReadOnly, Category = "SPPR") float MagnetRadius = 0.f;
	/** Hoe lang de boosts werken (langste van alle gekozen boosts). */
	UPROPERTY(BlueprintReadOnly, Category = "SPPR") float BoostDurationSeconds = 0.f;
	TArray<FSpprEffect> Effects;
	FSpprEffect ActiveEffects(float ElapsedSeconds) const;
};

UCLASS()
class MYPROJECT_API USpprApiSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	/** Adres van de API. Lokaal testen: zet op http://localhost:8000 */
	UPROPERTY(BlueprintReadWrite, Category = "SPPR")
	FString BaseUrl = TEXT("https://sppr-api.onrender.com");

	/** Is de speler gekoppeld (code ingevoerd of gestart via de website)? */
	UFUNCTION(BlueprintPure, Category = "SPPR")
	bool IsJoined() const { return !GameToken.IsEmpty(); }

	/** Personage + boosts van het huidige potje. Eerst Join With Code (of Join From Launch Link). */
	UFUNCTION(BlueprintPure, Category = "SPPR")
	FSpprLoadout GetLoadout() const { return Loadout; }

	/** Vergeet het huidige potje (bv. terug naar het startscherm). */
	UFUNCTION(BlueprintCallable, Category = "SPPR")
	void ResetSession();

	// ---- intern gebruikt door de blokken ----
	FString GameToken;
	FSpprLoadout Loadout;
	bool bRequestPending = false;
	bool bLaunchAttempted = false;
	bool bOffline = false;
	int32 Revision = 0;

	static USpprApiSubsystem* Get(const UObject* WorldContextObject);
	/** Leest het game-token uit de startlink: coincollector://start?token=XYZ */
	static FString TokenFromCommandLine();
	static FSpprLoadout ParseLoadout(const TSharedPtr<FJsonObject>& Json);
	/** Maakt van een API-foutantwoord een leesbare tekst. */
	static FString ErrorFromResponse(int32 Status, const FString& Body);
};
