#include "SpprApiActions.h"

#include "Dom/JsonObject.h"
#include "HttpModule.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Interfaces/IHttpResponse.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

namespace
{
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> MakeRequest(const USpprApiSubsystem* Api, const FString& Verb, const FString& Path)
	{
		TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Req = FHttpModule::Get().CreateRequest();
		Req->SetURL(Api->BaseUrl + Path);
		Req->SetVerb(Verb);
		Req->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
		Req->SetHeader(TEXT("Accept"), TEXT("application/json"));
		Req->SetTimeout(90.f); // de gratis server kan even moeten opstarten
		return Req;
	}

	TSharedPtr<FJsonObject> ParseJson(const FString& Body)
	{
		TSharedPtr<FJsonObject> Json;
		FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Body), Json);
		return Json;
	}
}

// ---------------------------------------------------------------- Join

USpprJoinWithCode* USpprJoinWithCode::JoinWithCode(UObject* WorldContextObject, const FString& Code)
{
	USpprJoinWithCode* Action = NewObject<USpprJoinWithCode>();
	Action->WorldContext = UGameplayStatics::GetGameInstance(WorldContextObject);
	Action->Code = Code.TrimStartAndEnd().ToUpper();
	Action->RegisterWithGameInstance(WorldContextObject);
	return Action;
}

USpprJoinWithCode* USpprJoinWithCode::JoinFromLaunchLink(UObject* WorldContextObject)
{
	USpprJoinWithCode* Action = NewObject<USpprJoinWithCode>();
	Action->WorldContext = UGameplayStatics::GetGameInstance(WorldContextObject);
	Action->LaunchToken = USpprApiSubsystem::TokenFromCommandLine();
	Action->RegisterWithGameInstance(WorldContextObject);
	return Action;
}

void USpprJoinWithCode::Activate()
{
	USpprApiSubsystem* Api = USpprApiSubsystem::Get(WorldContext.Get());
	if (!Api)
	{
		Finish(false, FSpprLoadout(), TEXT("SPPR-module niet gevonden"));
		return;
	}

	if (Api->bRequestPending || Api->IsJoined())
	{
		Finish(false, {}, TEXT("Er is al een potje actief."));
		return;
	}
	const bool bLink = !LaunchToken.IsEmpty();
	if (!bLink && Code.Len() != 6)
	{
		Finish(false, {}, TEXT("Neem de zes tekens van de website over."));
		return;
	}
	if (!bLink)
	{
		for (TCHAR C : Code)
		{
			if (!FChar::IsAlnum(C))
			{
				Finish(false, {}, TEXT("Gebruik alleen letters en cijfers."));
				return;
			}
		}
	}
	Api->bRequestPending = true;
	Revision = ++Api->Revision;
	auto Req = bLink ? MakeRequest(Api, TEXT("GET"), TEXT("/game/session"))
	                 : MakeRequest(Api, TEXT("POST"), TEXT("/game/join"));
	if (bLink) Req->SetHeader(TEXT("X-Game-Token"), LaunchToken);
	else Req->SetContentAsString(FString::Printf(TEXT("{\"code\":\"%s\"}"), *Code));
	Req->OnProcessRequestComplete().BindUObject(this, &USpprJoinWithCode::OnResponse);
	if (!Req->ProcessRequest() && Api->bRequestPending && Api->Revision == Revision)
	{
		OnResponse(Req, nullptr, false);
	}
}

void USpprJoinWithCode::OnResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bOk)
{
	USpprApiSubsystem* Api = USpprApiSubsystem::Get(WorldContext.Get());
	const int32 Status = Response.IsValid() ? Response->GetResponseCode() : 0;
	const FString Body = Response.IsValid() ? Response->GetContentAsString() : FString();

	if (!Api || Api->Revision != Revision || !Api->bRequestPending)
	{
		SetReadyToDestroy();
		return;
	}
	Api->bRequestPending = false;
	if (!bOk || Status < 200 || Status >= 300)
	{
		Finish(false, {}, USpprApiSubsystem::ErrorFromResponse(Status, Body));
		return;
	}

	const TSharedPtr<FJsonObject> Json = ParseJson(Body);
	FString Token = LaunchToken;
	FString State, Expiry;
	FDateTime Expires;
	const FSpprLoadout Parsed = USpprApiSubsystem::ParseLoadout(Json);
	if (!Json || Parsed.SessionId <= 0 || Parsed.Username.IsEmpty() ||
		!Json->TryGetStringField(TEXT("status"), State) ||
		!Json->TryGetStringField(TEXT("expires_at"), Expiry) ||
		!FDateTime::ParseIso8601(*Expiry, Expires) ||
		(Token.IsEmpty() && !Json->TryGetStringField(TEXT("game_token"), Token)) || Token.IsEmpty())
	{
		Finish(false, {}, TEXT("Onvolledig antwoord van de API. Maak een nieuw potje aan."));
		return;
	}
	if (State != TEXT("started") || Expires <= FDateTime::UtcNow())
	{
		Finish(false, {}, TEXT("Dit potje is afgelopen of verlopen. Start een nieuw potje."));
		return;
	}
	Api->GameToken = Token;
	Api->Loadout = Parsed;
	Finish(true, Api->Loadout, FString());
}

void USpprJoinWithCode::Finish(bool bSuccess, const FSpprLoadout& Loadout, const FString& Error)
{
	(bSuccess ? Success : Failed).Broadcast(Loadout, Error);
	SetReadyToDestroy();
}

// ---------------------------------------------------------------- Score

USpprSendScore* USpprSendScore::SendScore(UObject* WorldContextObject, int32 Score, int32 Coins, int32 GoldenCoins, int32 Level, int32 DurationSeconds)
{
	USpprSendScore* Action = NewObject<USpprSendScore>();
	Action->WorldContext = UGameplayStatics::GetGameInstance(WorldContextObject);
	Action->Score = FMath::Max(0, Score);
	Action->Coins = FMath::Max(0, Coins);
	Action->GoldenCoins = FMath::Max(0, GoldenCoins);
	Action->Level = FMath::Clamp(Level, 1, 99);
	Action->DurationSeconds = FMath::Clamp(DurationSeconds, 0, 3600);
	Action->RegisterWithGameInstance(WorldContextObject);
	return Action;
}

void USpprSendScore::Activate()
{
	USpprApiSubsystem* Api = USpprApiSubsystem::Get(WorldContext.Get());
	if (!Api || !Api->IsJoined())
	{
		Finish(false, 0, 0, false, TEXT("Niet gekoppeld: eerst Join With Code."));
		return;
	}

	if (Api->bRequestPending || GoldenCoins > Coins)
	{
		Finish(false, 0, 0, false, TEXT("Score al onderweg of ongeldige muntentelling."));
		return;
	}
	Api->bRequestPending = true;
	Revision = ++Api->Revision;
	auto Req = MakeRequest(Api, TEXT("POST"), TEXT("/game/session/finish"));
	Req->SetHeader(TEXT("X-Game-Token"), Api->GameToken);
	Req->SetContentAsString(FString::Printf(
		TEXT("{\"score\":%d,\"coins_collected\":%d,\"golden_coins_collected\":%d,\"level\":%d,\"duration_seconds\":%d}"),
		Score, Coins, GoldenCoins, Level, DurationSeconds));
	Req->OnProcessRequestComplete().BindUObject(this, &USpprSendScore::OnResponse);
	if (!Req->ProcessRequest() && Api->bRequestPending && Api->Revision == Revision)
	{
		OnResponse(Req, nullptr, false);
	}
}

void USpprSendScore::OnResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bOk)
{
	USpprApiSubsystem* Api = USpprApiSubsystem::Get(WorldContext.Get());
	if (!Api || Api->Revision != Revision || !Api->bRequestPending)
	{
		SetReadyToDestroy();
		return;
	}
	Api->bRequestPending = false;
	const int32 Status = Response.IsValid() ? Response->GetResponseCode() : 0;
	const FString Body = Response.IsValid() ? Response->GetContentAsString() : FString();
	if (!bOk || Status < 200 || Status >= 300)
	{
		if (Status == 401 || Status == 409 || Status == 410) Api->ResetSession();
		Finish(false, 0, 0, false, USpprApiSubsystem::ErrorFromResponse(Status, Body));
		return;
	}

	int32 Earned = 0, Balance = 0;
	bool bHighscore = false;
	const TSharedPtr<FJsonObject> Json = ParseJson(Body);
	if (!Json || !Json->TryGetNumberField(TEXT("coins_earned"), Earned) ||
		!Json->TryGetNumberField(TEXT("coins_balance"), Balance) ||
		!Json->TryGetBoolField(TEXT("new_highscore"), bHighscore))
	{
		Finish(false, 0, 0, false, TEXT("Geen bevestiging van de API."));
		return;
	}
	Api->ResetSession();
	Finish(true, Earned, Balance, bHighscore, FString());
}

void USpprSendScore::Finish(bool bSuccess, int32 Earned, int32 Balance, bool bHighscore, const FString& Error)
{
	(bSuccess ? Success : Failed).Broadcast(Earned, Balance, bHighscore, Error);
	SetReadyToDestroy();
}
