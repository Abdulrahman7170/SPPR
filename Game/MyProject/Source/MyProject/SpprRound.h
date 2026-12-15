#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SpprApiSubsystem.h"
#include "SpprRound.generated.h"

class ASpprArenaMode;
class SEditableTextBox;
class STextBlock;

/** Draait in MainMenu, Main en de los te bouwen arena. Het token blijft in de GameInstance. */
UCLASS()
class MYPROJECT_API USpprRound : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;
	virtual TStatId GetStatId() const override;
	virtual void Deinitialize() override;

private:
	enum class EPhase { Boot, Menu, Joining, Playing, Saving, Retry, Result, Inactive };
	EPhase Phase = EPhase::Boot;
	UPROPERTY() TObjectPtr<USpprApiSubsystem> Api;
	UPROPERTY() TObjectPtr<ASpprArenaMode> Arena;
	bool bMenuMap = false;
	float Elapsed = 0.f;
	int32 Duration = 60;
	int32 Score = 0, Coins = 0, Golden = 0;

	void Boot();
	void Join(bool bLink);
	void Start();
	void Submit();
	void BackToMenu();
	UFUNCTION() void Joined(const FSpprLoadout& Loadout, const FString& Error);
	UFUNCTION() void JoinFailed(const FSpprLoadout& Loadout, const FString& Error);
	UFUNCTION() void Saved(int32 Earned, int32 Balance, bool bBest, const FString& Error);
	UFUNCTION() void SaveFailed(int32 Earned, int32 Balance, bool bBest, const FString& Error);

	// De oorspronkelijke Main-map gebruikt BP_Coin en een eigen ThirdPerson-character.
	float WalkSpeed = 0.f, JumpVelocity = 0.f;
	TWeakObjectPtr<class ACharacter> Character;
	TArray<TWeakObjectPtr<AActor>> Pickups;
	FDelegateHandle SpawnHandle;
	void WatchActor(AActor* Actor);
	void HideRoundWidget(FName WidgetClass);
	void StepMain(const FSpprEffect& Effect);
	UFUNCTION() void Collect(AActor* Pickup, AActor* Other);
	UFUNCTION() void CoinDestroyed(AActor* Pickup);
	UFUNCTION() void EndTrigger(AActor* Trigger, AActor* Other);

	TSharedPtr<SWidget> Overlay;
	TSharedPtr<SEditableTextBox> CodeBox;
	TSharedPtr<STextBlock> Stats;
	void ClearOverlay();
	void ShowPanel(EPhase Next, FString Message = {});
	void ShowHud();
	void UpdateHud();
};
