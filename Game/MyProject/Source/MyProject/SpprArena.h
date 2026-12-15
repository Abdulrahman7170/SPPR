#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SpprArena.generated.h"

class ACameraActor;
class UMaterialInterface;
class USceneComponent;
class UStaticMesh;
struct FSpprLoadout;

/** Speelbare arena voor de lokale build zonder de externe Blueprint-assets. */
UCLASS()
class MYPROJECT_API ASpprArenaMode final : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASpprArenaMode();
	void StartRound(const FSpprLoadout& Loadout);
	void StepRound(float DeltaSeconds, float Speed, float Jump, float MagnetRadius, float CoinMultiplier);

	int32 Score = 0;
	int32 Coins = 0;
	int32 GoldenCoins = 0;

private:
	virtual void BeginPlay() override;
	void FollowPlayer();
	void AddShape(USceneComponent* Parent, UStaticMesh* Mesh, FVector Position, FVector Size,
		FColor Color, FRotator Rotation = FRotator::ZeroRotator);

	UPROPERTY() TObjectPtr<UStaticMesh> Box;
	UPROPERTY() TObjectPtr<UStaticMesh> Disk;
	UPROPERTY() TObjectPtr<UStaticMesh> Cone;
	UPROPERTY() TObjectPtr<UMaterialInterface> Paint;
	UPROPERTY() TObjectPtr<ACameraActor> Camera;
	UPROPERTY() TObjectPtr<AActor> Runner;
	UPROPERTY() TArray<TObjectPtr<USceneComponent>> Pickups;
	TArray<float> RespawnAt;
	FVector Feet = FVector::ZeroVector;
	float Elapsed = 0.f;
	float VerticalSpeed = 0.f;
	bool bJumpHeld = false;
};
