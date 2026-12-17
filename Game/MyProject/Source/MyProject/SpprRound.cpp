#include "SpprRound.h"

#include "SpprApiActions.h"
#include "SpprArena.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "LatentActions.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "TimerManager.h"
#include "UObject/UnrealType.h"
#include "Widgets/Input/SEditableTextBox.h"

namespace
{
	// De Manny- en Quinn-materialen uit Content/Characters delen deze parameters.
	// Gebruik alleen dynamische instanties, zodat de originele skin intact blijft.
	void ApplyCharacterStyle(ACharacter* Player, const FString& Code)
	{
		const bool bGold = Code == TEXT("golden_skin");
		if (!bGold && Code != TEXT("robot")) return;
		USkeletalMeshComponent* Mesh = Player->GetMesh();
		if (!Mesh) return;
		const FLinearColor Tint = bGold ? FLinearColor(1.f, .55f, .045f) : FLinearColor(.07f, .42f, .85f);
		for (int32 Slot = 0; Slot < Mesh->GetNumMaterials(); ++Slot)
		{
			UMaterialInterface* Material = Mesh->GetMaterial(Slot);
			FLinearColor Current;
			if (!Material || !Material->GetVectorParameterValue(FMaterialParameterInfo(TEXT("Paint Tint")), Current)) continue;
			if (auto* Instance = Mesh->CreateDynamicMaterialInstance(Slot))
			{
				Instance->SetVectorParameterValue(TEXT("Paint Tint"), Tint);
				Instance->SetScalarParameterValue(TEXT("MetalPaintMetallic"), .9f);
				Instance->SetScalarParameterValue(TEXT("MetalPaintRoughness"), bGold ? .24f : .38f);
			}
		}
	}
}

TStatId USpprRound::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(USpprRound, STATGROUP_Tickables);
}

void USpprRound::Deinitialize()
{
	if (SpawnHandle.IsValid()) GetWorld()->RemoveOnActorSpawnedHandler(SpawnHandle);
	ClearOverlay();
	Super::Deinitialize();
}

void USpprRound::Boot()
{
	UWorld* World = GetWorld();
	if (!World->HasBegunPlay()) return;
	Phase = EPhase::Inactive;
	if (!World->IsGameWorld() || World->IsNetMode(NM_DedicatedServer)) return;
	const FString Map = UGameplayStatics::GetCurrentLevelName(World);
	bMenuMap = Map == TEXT("MainMenu");
	Arena = Cast<ASpprArenaMode>(World->GetAuthGameMode());
	if (!Arena && !bMenuMap && Map != TEXT("Main")) return;
	Api = USpprApiSubsystem::Get(World);
	if (!Api || !World->GetFirstPlayerController() || !World->GetGameViewport()) return;
	if (!bMenuMap && Api->IsJoined())
	{
		Start();
		return;
	}
	if (!Api->bLaunchAttempted)
	{
		Api->bLaunchAttempted = true;
		if (!USpprApiSubsystem::TokenFromCommandLine().IsEmpty())
		{
			Join(true);
			return;
		}
	}
	// Een lokaal potje vanuit het bestaande Blueprint-menu blijft ongewijzigd.
	if (Arena) ShowPanel(EPhase::Menu);
}

void USpprRound::Join(bool bLink)
{
	if (Api->bRequestPending) return;
	auto* Request = bLink ? USpprJoinWithCode::JoinFromLaunchLink(this)
		: USpprJoinWithCode::JoinWithCode(this, CodeBox->GetText().ToString());
	ShowPanel(EPhase::Joining, TEXT("Je potje wordt opgehaald. De eerste keer kan dit even duren."));
	Request->Success.AddDynamic(this, &USpprRound::Joined);
	Request->Failed.AddDynamic(this, &USpprRound::JoinFailed);
	Request->Activate();
}

void USpprRound::Joined(const FSpprLoadout& Loadout, const FString& Error)
{
	UE_LOG(LogTemp, Display, TEXT("SPPR: session %d connected (%d upgrades)"), Loadout.SessionId, Loadout.Upgrades.Num());
	if (bMenuMap)
	{
		UGameplayStatics::OpenLevel(this, TEXT("/Game/Maps/Main"));
		return;
	}
	Start();
}

void USpprRound::JoinFailed(const FSpprLoadout& Loadout, const FString& Error)
{
	ShowPanel(EPhase::Menu, Error);
}

void USpprRound::Start()
{
	Phase = EPhase::Playing;
	Elapsed = 0.f;
	Duration = FMath::Clamp(60 + Api->Loadout.ExtraSeconds, 60, 3600);
	Score = Coins = Golden = 0;
	if (Arena)
	{
		Arena->StartRound(Api->Loadout);
	}
	else
	{
		// In een online ronde beheert één klok zowel de boosts als de eindscore.
		HideRoundWidget(TEXT("WBP_Timer_C"));
		for (TActorIterator<AActor> It(GetWorld()); It; ++It) WatchActor(*It);
		SpawnHandle = GetWorld()->AddOnActorSpawnedHandler(
			FOnActorSpawned::FDelegate::CreateUObject(this, &USpprRound::WatchActor));
	}
	ShowHud();
}

void USpprRound::HideRoundWidget(FName WidgetClass)
{
	TArray<UUserWidget*> Widgets;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(this, Widgets, UUserWidget::StaticClass(), true);
	for (UUserWidget* Widget : Widgets)
	{
		if (Widget->GetClass()->GetFName() == WidgetClass)
		{
			GetWorld()->GetTimerManager().ClearAllTimersForObject(Widget);
			GetWorld()->GetLatentActionManager().RemoveActionsForObject(Widget);
			Widget->RemoveFromParent();
		}
	}
}

void USpprRound::WatchActor(AActor* Actor)
{
	const FName Name = Actor->GetClass()->GetFName();
	// BP_CoinSpawner maakt de munten aan en mag nooit zelf worden opgepakt.
	if (Name == TEXT("BP_Coin_C") || Name == TEXT("BP_GoldenCoin_C"))
	{
		Pickups.Add(Actor);
		Actor->OnActorBeginOverlap.AddUniqueDynamic(this, &USpprRound::Collect);
		Actor->OnDestroyed.AddUniqueDynamic(this, &USpprRound::CoinDestroyed);
	}
	else if (Name == TEXT("BP_Finish_C") || Name == TEXT("BP_Death_C") || Name == TEXT("BP_LavaNPC_C"))
	{
		Actor->OnActorBeginOverlap.AddUniqueDynamic(this, &USpprRound::EndTrigger);
	}
}

void USpprRound::EndTrigger(AActor* Trigger, AActor* Other)
{
	if (Phase == EPhase::Playing && Other && Other == UGameplayStatics::GetPlayerPawn(this, 0))
	{
		Submit();
	}
}

void USpprRound::CoinDestroyed(AActor* Pickup)
{
	// BP_Coin telt eerst CoinValue op bij Score en verwijdert zichzelf al bij
	// de component-overlap. De actor-overlap wordt dan niet meer verstuurd.
	if (Phase != EPhase::Playing || GetWorld()->bIsTearingDown) return;
	APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Player) return;
	const auto* Points = FindFProperty<FIntProperty>(Player->GetClass(), TEXT("Score"));
	if (Pickup->IsOverlappingActor(Player) || (Points && Points->GetPropertyValue_InContainer(Player) > Score))
	{
		Collect(Pickup, Player);
	}
}

void USpprRound::Collect(AActor* Pickup, AActor* Other)
{
	if (Phase != EPhase::Playing || !Other || Other != UGameplayStatics::GetPlayerPawn(this, 0)) return;
	// Eerst uit de lijst halen zodat overlap, magneet en Destroy samen slechts één munt opleveren.
	if (!Pickups.RemoveSingleSwap(Pickup)) return;
	const auto* Value = FindFProperty<FIntProperty>(Pickup->GetClass(), TEXT("CoinValue"));
	const int32 Points = Value ? FMath::Max(1, Value->GetPropertyValue_InContainer(Pickup)) : 1;
	const bool bGold = Points == 10 || Pickup->ActorHasTag(TEXT("Golden")) || Pickup->GetClass()->GetFName() == TEXT("BP_GoldenCoin_C");
	const int32 Amount = FMath::Max(1, FMath::RoundToInt(Api->Loadout.ActiveEffects(Elapsed).Coins));
	Coins += bGold ? 10 * Amount : Amount;
	if (bGold) Golden += 10 * Amount;
	Score += bGold ? 10 : Points;
	if (const auto* PlayerScore = FindFProperty<FIntProperty>(Other->GetClass(), TEXT("Score")))
	{
		PlayerScore->SetPropertyValue_InContainer(Other, Score);
	}
	if (IsValid(Pickup) && !Pickup->IsActorBeingDestroyed()) Pickup->Destroy();
}

void USpprRound::StepMain(const FSpprEffect& Effect)
{
	ACharacter* Player = UGameplayStatics::GetPlayerCharacter(this, 0);
	if (!Player) return;
	auto* Movement = Player->GetCharacterMovement();
	if (Player != Character.Get())
	{
		Character = Player;
		ApplyCharacterStyle(Player, Api->Loadout.Character);
		WalkSpeed = Movement->MaxWalkSpeed;
		JumpVelocity = Movement->JumpZVelocity;
	}
	Movement->MaxWalkSpeed = WalkSpeed * Effect.Speed;
	Movement->JumpZVelocity = JumpVelocity * Effect.Jump;
	for (int32 Index = Pickups.Num() - 1; Index >= 0; --Index)
	{
		AActor* Coin = Pickups[Index].Get();
		if (!Coin) Pickups.RemoveAtSwap(Index);
		else if (Effect.Radius > 0.f && Player->GetDistanceTo(Coin) <= Effect.Radius) Collect(Coin, Player);
	}
}

void USpprRound::Tick(float DeltaSeconds)
{
	if (Phase == EPhase::Boot) Boot();
	if (Phase != EPhase::Playing) return;

	const FSpprEffect Effect = Api->Loadout.ActiveEffects(Elapsed);
	if (Arena)
	{
		Arena->StepRound(DeltaSeconds, Effect.Speed, Effect.Jump, Effect.Radius, Effect.Coins);
		Score = Arena->Score;
		Coins = Arena->Coins;
		Golden = Arena->GoldenCoins;
	}
	else StepMain(Effect);
	Elapsed += DeltaSeconds;
	UpdateHud();
	if (Elapsed >= Duration) Submit();
}

void USpprRound::Submit()
{
	if (Api->bOffline)
	{
		ShowPanel(EPhase::Result, TEXT("Oefenpotje afgerond. Je score wordt niet opgeslagen."));
		return;
	}
	if (Api->bRequestPending) return;
	if (!Arena)
	{
		// De bestaande finish toont een eigen scherm en de doodstriggers
		// openen na een Delay een andere map. Wacht eerst op de API.
		UGameplayStatics::SetGamePaused(this, true);
		HideRoundWidget(TEXT("WBP_Finish_C"));
	}
	ShowPanel(EPhase::Saving, TEXT("Je score wordt opgeslagen..."));
	const int32 Seconds = FMath::Clamp(FMath::RoundToInt(Elapsed), 0, Duration);
	auto* Request = USpprSendScore::SendScore(this, Score, Coins, Golden, 1, Seconds);
	Request->Success.AddDynamic(this, &USpprRound::Saved);
	Request->Failed.AddDynamic(this, &USpprRound::SaveFailed);
	Request->Activate();
}

void USpprRound::Saved(int32 Earned, int32 Balance, bool bBest, const FString& Error)
{
	UE_LOG(LogTemp, Display, TEXT("SPPR: score saved (%d points, %d coins, %d gold, %d seconds)"), Score, Earned, Golden, FMath::Min(Duration, FMath::RoundToInt(Elapsed)));
	ShowPanel(EPhase::Result, FString::Printf(TEXT("%s+%d coins   /   Saldo %d"),
		(bBest && Score > 0) ? TEXT("Nieuw record!   ") : TEXT("Opgeslagen.   "), Earned, Balance));
}

void USpprRound::SaveFailed(int32 Earned, int32 Balance, bool bBest, const FString& Error)
{
	UE_LOG(LogTemp, Warning, TEXT("SPPR: no score confirmation"));
	ShowPanel(Api->IsJoined() ? EPhase::Retry : EPhase::Result, Error + TEXT(" Controleer je score op de website."));
}

void USpprRound::BackToMenu()
{
	Api->ResetSession();
	if (Arena) ShowPanel(EPhase::Menu);
	else
	{
		UGameplayStatics::SetGamePaused(this, false);
		UGameplayStatics::OpenLevel(this, TEXT("/Game/Maps/MainMenu"));
	}
}
