#include "SpprRound.h"

#include "SpprArena.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
	const FLinearColor Lilac(0.71f, 0.63f, 1.f);
	const FLinearColor Gold(1.f, 0.71f, 0.16f);
	const FLinearColor White(0.98f, 0.96f, 1.f);
	const FLinearColor Ink(0.026f, 0.012f, 0.075f, 0.98f);

	TSharedRef<STextBlock> Label(const FString& Text, int32 Size, FLinearColor Color)
	{
		return SNew(STextBlock).Text(FText::FromString(Text)).ColorAndOpacity(Color)
			.Font(FCoreStyle::GetDefaultFontStyle("Bold", Size)).Justification(ETextJustify::Center);
	}

	TSharedRef<SWidget> Button(const FString& Text, FOnClicked Action, bool bPrimary)
	{
		static const FButtonStyle Primary = FButtonStyle()
			.SetNormal(FSlateRoundedBoxBrush(Gold, 9.f))
			.SetHovered(FSlateRoundedBoxBrush(FLinearColor(1.f, .84f, .35f), 9.f))
			.SetPressed(FSlateRoundedBoxBrush(FLinearColor(.92f, .52f, .10f), 9.f));
		static const FButtonStyle Secondary = FButtonStyle()
			.SetNormal(FSlateRoundedBoxBrush(FLinearColor(.13f, .06f, .30f), 9.f))
			.SetHovered(FSlateRoundedBoxBrush(FLinearColor(.22f, .11f, .48f), 9.f))
			.SetPressed(FSlateRoundedBoxBrush(FLinearColor(.10f, .04f, .25f), 9.f));
		return SNew(SButton).ButtonStyle(bPrimary ? &Primary : &Secondary)
			.OnClicked(Action).ContentPadding(FMargin(18, 10)).HAlign(HAlign_Center)
			[ Label(Text, 14, bPrimary ? Ink : White) ];
	}
}

void USpprRound::ClearOverlay()
{
	if (Overlay && GetWorld() && GetWorld()->GetGameViewport())
	{
		GetWorld()->GetGameViewport()->RemoveViewportWidgetContent(Overlay.ToSharedRef());
	}
	Overlay.Reset();
	CodeBox.Reset();
	Stats.Reset();
}

void USpprRound::ShowPanel(EPhase Next, FString Message)
{
	Phase = Next;
	ClearOverlay();
	const bool bMenu = Phase == EPhase::Menu;
	const bool bScore = Phase == EPhase::Result || Phase == EPhase::Retry || Phase == EPhase::Saving;
	const bool bError = Phase == EPhase::Retry || (bMenu && !Message.IsEmpty());
	static const FSlateRoundedBoxBrush Card(Ink, 20.f, FLinearColor(.37f,.2f,.75f), 1.5f);
	static const FSlateRoundedBoxBrush Shade(FLinearColor(.008f,.004f,.025f,.54f), 0.f);

	auto Column = SNew(SVerticalBox);
	Column->AddSlot().AutoHeight()[ Label(TEXT("S P P R     /     C O I N   C O L L E C T O R"), 11, Gold) ];
	const FString Title = bScore ? FString::Printf(TEXT("%d punten"), Score)
		: bMenu ? TEXT("Speel met je account") : TEXT("Verbinden...");
	Column->AddSlot().AutoHeight().Padding(0, 10)[ Label(Title, 25, White) ];
	if (bMenu)
	{
		Column->AddSlot().AutoHeight()[ Label(TEXT("Klik op Speel bij Mijn account op de website.\nVul hier je spelcode in."), 12, Lilac) ];
		Column->AddSlot().AutoHeight().Padding(0, 18, 0, 6)
		[
			SAssignNew(CodeBox, SEditableTextBox)
			.Font(FCoreStyle::GetDefaultFontStyle("Bold", 22))
			.Justification(ETextJustify::Center).HintText(FText::FromString(TEXT("ABC123")))
			.Padding(FMargin(8)).SelectAllTextWhenFocused(true)
			.OnTextCommitted_Lambda([this](const FText&, ETextCommit::Type Type)
			{
				if (Type == ETextCommit::OnEnter && Phase == EPhase::Menu) Join(false);
			})
		];
	}
	if (bScore)
	{
		Column->AddSlot().AutoHeight()[ Label(FString::Printf(TEXT("%d coins   /   %d goud"), Coins, Golden), 14, Gold) ];
	}
	if (!Message.IsEmpty())
	{
		auto Info = Label(Message, 12, bError ? FLinearColor(1.f,.38f,.34f) : Lilac);
		Info->SetWrapTextAt(400.f);
		Column->AddSlot().AutoHeight().Padding(0, 8)[ Info ];
	}
	if (bMenu)
	{
		Column->AddSlot().AutoHeight().Padding(0, 6)
		[ Button(TEXT("Start potje"), FOnClicked::CreateLambda([this]() { Join(false); return FReply::Handled(); }), true) ];
		Column->AddSlot().AutoHeight()
		[ Button(Arena ? TEXT("Oefenen zonder account") : TEXT("Naar het hoofdmenu"), FOnClicked::CreateLambda([this]()
		{
			if (Arena)
			{
				Api->bOffline = true;
				Start();
			}
			else
			{
				Phase = EPhase::Inactive;
				ClearOverlay();
			}
			return FReply::Handled();
		}), false) ];
	}
	if (Phase == EPhase::Retry)
	{
		Column->AddSlot().AutoHeight().Padding(0, 6)
		[ Button(TEXT("Opnieuw versturen"), FOnClicked::CreateLambda([this]() { Submit(); return FReply::Handled(); }), true) ];
	}
	if (Phase == EPhase::Retry || Phase == EPhase::Result)
	{
		Column->AddSlot().AutoHeight().Padding(0, 8, 0, 0)
		[ Button(TEXT("Terug naar start"), FOnClicked::CreateLambda([this]() { BackToMenu(); return FReply::Handled(); }), Phase == EPhase::Result) ];
	}
	Overlay = SNew(SBorder).BorderImage(&Shade).Padding(12)
		.HAlign(HAlign_Center).VAlign(VAlign_Center)
		[
			SNew(SScaleBox).Stretch(EStretch::ScaleToFit).StretchDirection(EStretchDirection::DownOnly)
			[
				SNew(SBorder).BorderImage(&Card).Padding(32)
				[ SNew(SBox).WidthOverride(404)[ Column ] ]
			]
		];
	GetWorld()->GetGameViewport()->AddViewportWidgetContent(Overlay.ToSharedRef(), 500);
	auto* PC = GetWorld()->GetFirstPlayerController();
	PC->bShowMouseCursor = true;
	FInputModeUIOnly Input;
	if (CodeBox) Input.SetWidgetToFocus(CodeBox);
	Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	PC->SetInputMode(Input);
}

void USpprRound::ShowHud()
{
	ClearOverlay();
	static const FSlateRoundedBoxBrush Bar(Ink, 14.f);
	Stats = Label(TEXT(""), 16, Gold);
	const FString Player = Api->bOffline ? TEXT("Oefenen") : Api->Loadout.Username;
	Overlay = SNew(SVerticalBox).Visibility(EVisibility::HitTestInvisible)
		+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 18)
		[
			SNew(SBorder).BorderImage(&Bar).Padding(FMargin(22, 10))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 22, 0)
				[ Label(Player, 13, White) ]
				+ SHorizontalBox::Slot().AutoWidth()[ Stats.ToSharedRef() ]
			]
		]
		+ SVerticalBox::Slot().FillHeight(1.f).HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(0,18)
		[
			SNew(SBorder).BorderImage(&Bar).Padding(FMargin(18, 8))
			[ Label(TEXT("WASD   bewegen       Spatie   springen       Goud   +10 punten"), 11, White) ]
		];
	UpdateHud();
	GetWorld()->GetGameViewport()->AddViewportWidgetContent(Overlay.ToSharedRef(), 500);
	auto* PC = GetWorld()->GetFirstPlayerController();
	PC->bShowMouseCursor = false;
	PC->SetInputMode(FInputModeGameOnly());
}

void USpprRound::UpdateHud()
{
	Stats->SetText(FText::FromString(FString::Printf(TEXT("%02d s     /     %d punten     /     %d coins"),
		FMath::Max(0, Duration - FMath::FloorToInt(Elapsed)), Score, Coins)));
}
