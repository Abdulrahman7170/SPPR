// SPPR Coin Collector - Blueprint-blokken voor de online API.
// In een Blueprint: rechtsklik en zoek op "SPPR".
#pragma once

#include "CoreMinimal.h"
#include "Interfaces/IHttpRequest.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "SpprApiSubsystem.h"
#include "SpprApiActions.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSpprJoinResult, const FSpprLoadout&, Loadout, const FString&, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FSpprScoreResult, int32, CoinsEarned, int32, CoinsBalance, bool, NewHighscore, const FString&, Error);

/** Koppelt de game aan de speler met de code van 6 tekens van de website. */
UCLASS()
class MYPROJECT_API USpprJoinWithCode : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable) FSpprJoinResult Success;
	UPROPERTY(BlueprintAssignable) FSpprJoinResult Failed;

	/** Typ de code in die de website laat zien na "Speel". */
	UFUNCTION(BlueprintCallable, Category = "SPPR", meta = (BlueprintInternalUseOnly = "true", WorldContext = "WorldContextObject"))
	static USpprJoinWithCode* JoinWithCode(UObject* WorldContextObject, const FString& Code);

	/** Gebruikt de startlink van de website (coincollector://...). Geen link? Dan gaat hij naar Failed: toon dan het code-scherm. */
	UFUNCTION(BlueprintCallable, Category = "SPPR", meta = (BlueprintInternalUseOnly = "true", WorldContext = "WorldContextObject"))
	static USpprJoinWithCode* JoinFromLaunchLink(UObject* WorldContextObject);

	virtual void Activate() override;

private:
	TWeakObjectPtr<UObject> WorldContext;
	FString Code;
	FString LaunchToken;
	int32 Revision = 0;
	void OnResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bOk);
	void Finish(bool bSuccess, const FSpprLoadout& Loadout, const FString& Error);
};

/** Stuurt de eindscore naar de API. De coins komen dan op het account van de speler. */
UCLASS()
class MYPROJECT_API USpprSendScore : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable) FSpprScoreResult Success;
	UPROPERTY(BlueprintAssignable) FSpprScoreResult Failed;

	UFUNCTION(BlueprintCallable, Category = "SPPR", meta = (BlueprintInternalUseOnly = "true", WorldContext = "WorldContextObject", AdvancedDisplay = "DurationSeconds"))
	static USpprSendScore* SendScore(UObject* WorldContextObject, int32 Score, int32 Coins, int32 GoldenCoins = 0, int32 Level = 1, int32 DurationSeconds = 0);

	virtual void Activate() override;

private:
	TWeakObjectPtr<UObject> WorldContext;
	int32 Score = 0, Coins = 0, GoldenCoins = 0, Level = 1, DurationSeconds = 0;
	int32 Revision = 0;
	void OnResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bOk);
	void Finish(bool bSuccess, int32 Earned, int32 Balance, bool bHighscore, const FString& Error);
};
