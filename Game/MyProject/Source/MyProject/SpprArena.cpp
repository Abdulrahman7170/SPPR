#include "SpprArena.h"

#include "SpprApiSubsystem.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	const FColor Ink(36, 44, 75), Amber(255, 171, 27), Cream(255, 241, 191);
	const FVector SpawnPoint(-850, 0, 0);
	// Plaats het hele eiland boven de standaard BSP-kubus van /Engine/Maps/Entry.
	const FVector Origin(0, 0, 3000);

	USceneComponent* MakeRoot(UWorld* World)
	{
		AActor* Actor = World->SpawnActor<AActor>();
		auto* Root = NewObject<USceneComponent>(Actor);
		Actor->SetRootComponent(Root);
		Root->RegisterComponent();
		return Root;
	}

	bool IsGolden(int32 Index) { return Index % 9 == 2; }
}

ASpprArenaMode::ASpprArenaMode()
{
	DefaultPawnClass = nullptr;
	Box = ConstructorHelpers::FObjectFinder<UStaticMesh>(TEXT("/Engine/BasicShapes/Cube.Cube")).Object;
	Disk = ConstructorHelpers::FObjectFinder<UStaticMesh>(TEXT("/Engine/BasicShapes/Cylinder.Cylinder")).Object;
	Cone = ConstructorHelpers::FObjectFinder<UStaticMesh>(TEXT("/Engine/BasicShapes/Cone.Cone")).Object;
	Paint = ConstructorHelpers::FObjectFinder<UMaterialInterface>(
		TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")).Object;
}

void ASpprArenaMode::AddShape(USceneComponent* Parent, UStaticMesh* Mesh, FVector Position,
	FVector Size, FColor Color, FRotator Rotation)
{
	auto* Part = NewObject<UStaticMeshComponent>(Parent->GetOwner());
	Part->SetupAttachment(Parent);
	Part->SetStaticMesh(Mesh);
	Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Part->SetRelativeTransform(FTransform(Rotation, Position, Size / 100.0));
	if (auto* Material = Part->CreateDynamicMaterialInstance(0, Paint))
	{
		Material->SetVectorParameterValue(TEXT("Color"), FLinearColor::FromSRGBColor(Color));
	}
	Part->RegisterComponent();
}

void ASpprArenaMode::BeginPlay()
{
	Super::BeginPlay();
	USceneComponent* Field = MakeRoot(GetWorld());
	Field->SetWorldLocation(Origin);
	auto* Sun = NewObject<UDirectionalLightComponent>(Field->GetOwner());
	Sun->SetupAttachment(Field);
	Sun->SetMobility(EComponentMobility::Movable);
	Sun->SetRelativeRotation(FRotator(-56, 35, 0));
	Sun->SetIntensity(5.f);
	Sun->RegisterComponent();

	// Grasveld op een eiland, met een lage rand die de speler in beeld houdt.
	AddShape(Field, Box, {0, 0, -235}, {25000, 25000, 50}, FColor(47, 150, 203));
	AddShape(Field, Box, {0, 0, -110}, {2850, 2050, 210}, FColor(150, 95, 63));
	for (int32 X = -3; X <= 3; ++X)
	{
		for (int32 Y = -2; Y <= 2; ++Y)
		{
			AddShape(Field, Box, {X * 400., Y * 400., -20}, {400, 400, 40},
				(X + Y) % 2 ? FColor(89, 190, 133) : FColor(99, 202, 139));
		}
	}
	for (int32 Side : {-1, 1})
	{
		AddShape(Field, Box, {Side * 1400., 0, 7}, {35, 2035, 28}, Cream);
		AddShape(Field, Box, {0, Side * 1000., 7}, {2800, 35, 28}, Cream);
		for (int32 I = -2; I <= 2; ++I)
		{
			const FVector Base(I * 580., Side * 1050., 0);
			AddShape(Field, Disk, Base, {58, 58, 240}, FColor(122, 67, 47));
			AddShape(Field, Cone, Base + FVector(0, 0, 165), {215, 215, 220}, FColor(25, 115, 98));
			AddShape(Field, Cone, Base + FVector(0, 0, 255), {155, 155, 210}, FColor(51, 164, 112));
		}
	}

	for (int32 I = 0; I < 35; ++I)
	{
		auto* Coin = NewObject<USceneComponent>(Field->GetOwner());
		Coin->SetupAttachment(Field);
		Coin->SetRelativeLocation({(I % 7 - 3) * 365. + 120., (I / 7 - 2) * 385., 65});
		Coin->RegisterComponent();
		Pickups.Add(Coin);
		const bool bGold = IsGolden(I);
		const FRotator Upright(90, 0, 0);
		AddShape(Coin, Disk, {0, 0, 0}, {68, 68, 14}, bGold ? Amber : FColor(154, 198, 239), Upright);
		AddShape(Coin, Disk, {0, 0, 0}, {52, 52, 16}, bGold ? FColor(255, 231, 82) : Cream, Upright);
		AddShape(Coin, Box, {0, 0, 0}, {18, 19, 19}, bGold ? Amber : FColor(77, 131, 203), FRotator(0, 0, 45));
		if (bGold) Coin->SetRelativeScale3D(FVector(1.3));
	}
	Camera = GetWorld()->SpawnActor<ACameraActor>();
	Camera->GetCameraComponent()->SetFieldOfView(75.f);
	StartRound(FSpprLoadout{});
}

void ASpprArenaMode::StartRound(const FSpprLoadout& Loadout)
{
	Coins = GoldenCoins = Score = 0;
	Elapsed = VerticalSpeed = 0.f;
	Feet = SpawnPoint;
	bJumpHeld = false;
	RespawnAt.Init(0.f, Pickups.Num());
	for (auto& Coin : Pickups) Coin->SetVisibility(true, true);

	if (Runner) Runner->Destroy();
	USceneComponent* Body = MakeRoot(GetWorld());
	Runner = Body->GetOwner();
	const bool bRobot = Loadout.Character == TEXT("robot");
	const FColor Jacket = bRobot ? FColor(88, 189, 239) :
		Loadout.Character == TEXT("golden_skin") ? Amber : FColor(249, 86, 68);
	AddShape(Body, Box, {0, 0, 65}, {60, 68, 79}, Jacket);
	AddShape(Body, Box, {-30, 0, 65}, {18, 45, 50}, Ink);
	AddShape(Body, Box, {0, 0, 136}, {78, 82, 72}, bRobot ? Ink : Cream);
	AddShape(Body, Box, {0, 0, 166}, {85, 90, 31}, Jacket);
	AddShape(Body, Box, {40, 0, 129}, {5, 65, 26}, bRobot ? FColor::Cyan : Ink);
	if (bRobot) AddShape(Body, Disk, {0, 0, 195}, {12, 12, 38}, Amber);
	for (int32 Side : {-1, 1})
	{
		AddShape(Body, Box, {4, Side * 21., 15}, {50, 34, 30}, Ink);
		AddShape(Body, Box, {0, Side * 44., 65}, {29, 21, 58}, Jacket);
	}
	Runner->SetActorLocation(Origin + Feet);
	FollowPlayer();
}

void ASpprArenaMode::FollowPlayer()
{
	if (!Camera) return;
	Camera->SetActorLocationAndRotation(Origin + FVector(Feet.X - 1000., Feet.Y, 1300.), FRotator(-47, 0, 0));
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC && PC->GetViewTarget() != Camera) PC->SetViewTarget(Camera);
}

void ASpprArenaMode::StepRound(float DeltaSeconds, float Speed, float Jump, float MagnetRadius, float CoinMultiplier)
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC || !Runner) return;
	Elapsed += DeltaSeconds;
	const auto Down = [PC](const FKey& Key, const FKey& Arrow)
	{
		return PC->IsInputKeyDown(Key) || PC->IsInputKeyDown(Arrow)
			|| PC->WasInputKeyJustPressed(Key) || PC->WasInputKeyJustPressed(Arrow);
	};
	const FVector Move = FVector(Down(EKeys::W, EKeys::Up) - Down(EKeys::S, EKeys::Down),
		Down(EKeys::D, EKeys::Right) - Down(EKeys::A, EKeys::Left), 0).GetSafeNormal();
	if (!Move.IsZero()) Runner->SetActorRotation(Move.Rotation());
	const bool bJump = PC->IsInputKeyDown(EKeys::SpaceBar) || PC->WasInputKeyJustPressed(EKeys::SpaceBar);
	if (bJump && !bJumpHeld && Feet.Z <= 0.) VerticalSpeed = 640.f * Jump;
	bJumpHeld = bJump;
	VerticalSpeed -= 1600.f * DeltaSeconds;
	Feet += Move * (590.f * Speed * DeltaSeconds);
	Feet.X = FMath::Clamp(Feet.X, -1330., 1330.);
	Feet.Y = FMath::Clamp(Feet.Y, -930., 930.);
	Feet.Z = FMath::Max(0., Feet.Z + VerticalSpeed * DeltaSeconds);
	if (Feet.Z == 0.) VerticalSpeed = 0.f;
	Runner->SetActorLocation(Origin + Feet + FVector(0, 0, Move.IsZero() ? 0.f : 7.f * FMath::Abs(FMath::Sin(Elapsed * 13.f))));
	FollowPlayer();

	for (int32 I = 0; I < Pickups.Num(); ++I)
	{
		USceneComponent* Coin = Pickups[I];
		if (Elapsed < RespawnAt[I]) continue;
		const float Phase = Elapsed * 3.f + I;
		FVector Point = Coin->GetRelativeLocation();
		Point.Z = 70.f + 10.f * FMath::Sin(Phase);
		Coin->SetRelativeLocationAndRotation(Point, FRotator(0, Phase * 44.f, 0));
		const double Distance = FVector::Dist(Feet + FVector(0, 0, 70), Point);
		if (RespawnAt[I] > 0.f)
		{
			// Geen automatische punten als iemand op dezelfde munt blijft staan.
			if (Distance < FMath::Max(130.f, MagnetRadius)) continue;
			RespawnAt[I] = 0.f;
			Coin->SetVisibility(true, true);
		}
		if (Distance > FMath::Max(86.f, MagnetRadius)) continue;

		const int32 Amount = FMath::Max(1, FMath::RoundToInt(CoinMultiplier));
		const int32 Reward = IsGolden(I) ? 10 : 1;

		Coins += Reward * Amount;
		if (IsGolden(I)) GoldenCoins += Reward * Amount;
		Score += Reward;

		Coin->SetVisibility(false, true);
		RespawnAt[I] = Elapsed + 7.f;
	}
}
