#include "SpprApiActions.h"

#include "Dom/JsonObject.h"
#include "HttpModule.h"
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
	Action->WorldContext = WorldContextObject;
	Action->Code = Code.TrimStartAndEnd().ToUpper();
	Action->RegisterWithGameInstance(WorldContextObject);
	return Action;
}

USpprJoinWithCode* USpprJoinWithCode::JoinFromLaunchLink(UObject* WorldContextObject)
{
	USpprJoinWithCode* Action = NewObject<USpprJoinWithCode>();
	Action->WorldContext = WorldContextObject;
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

	if (!LaunchToken.IsEmpty())
	{
		// Gestart via de website: token zit al in de startlink.
		Api->GameToken = LaunchToken;
		TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Req = MakeRequest(Api, TEXT("GET"), TEXT("/game/session"));
		Req->SetHeader(TEXT("X-Game-Token"), LaunchToken);
		Req->OnProcessRequestComplete().BindUObject(this, &USpprJoinWithCode::OnResponse);
		Req->ProcessRequest();
		return;
	}
	if (Code.IsEmpty())
	{
		Finish(false, FSpprLoadout(), TEXT("Geen startlink of code. Typ de code van de website in."));
		return;
	}

	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Req = MakeRequest(Api, TEXT("POST"), TEXT("/game/join"));
	Req->SetContentAsString(FString::Printf(TEXT("{\"code\":\"%s\"}"), *Code.ReplaceCharWithEscapedChar()));
	Req->OnProcessRequestComplete().BindUObject(this, &USpprJoinWithCode::OnResponse);
	Req->ProcessRequest();
}

void USpprJoinWithCode::OnResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bOk)
{
	USpprApiSubsystem* Api = USpprApiSubsystem::Get(WorldContext.Get());
	const int32 Status = Response.IsValid() ? Response->GetResponseCode() : 0;
	const FString Body = Response.IsValid() ? Response->GetContentAsString() : FString();

	if (!Api || !bOk || Status < 200 || Status >= 300)
	{
		if (Api && !LaunchToken.IsEmpty())
		{
			Api->ResetSession();
		}
		Finish(false, FSpprLoadout(), USpprApiSubsystem::ErrorFromResponse(Status, Body));
		return;
	}

	const TSharedPtr<FJsonObject> Json = ParseJson(Body);
	FString Token;
	if (Json.IsValid() && Json->TryGetStringField(TEXT("game_token"), Token))
	{
		Api->GameToken = Token;
	}
	Api->Loadout = USpprApiSubsystem::ParseLoadout(Json);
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
	Action->WorldContext = WorldContextObject;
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

	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Req = MakeRequest(Api, TEXT("POST"), TEXT("/game/session/finish"));
	Req->SetHeader(TEXT("X-Game-Token"), Api->GameToken);
	Req->SetContentAsString(FString::Printf(
		TEXT("{\"score\":%d,\"coins_collected\":%d,\"golden_coins_collected\":%d,\"level\":%d,\"duration_seconds\":%d}"),
		Score, Coins, GoldenCoins, Level, DurationSeconds));
	Req->OnProcessRequestComplete().BindUObject(this, &USpprSendScore::OnResponse);
	Req->ProcessRequest();
}

void USpprSendScore::OnResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bOk)
{
	const int32 Status = Response.IsValid() ? Response->GetResponseCode() : 0;
	const FString Body = Response.IsValid() ? Response->GetContentAsString() : FString();
	if (!bOk || Status < 200 || Status >= 300)
	{
		Finish(false, 0, 0, false, USpprApiSubsystem::ErrorFromResponse(Status, Body));
		return;
	}

	int32 Earned = 0, Balance = 0;
	bool bHighscore = false;
	if (const TSharedPtr<FJsonObject> Json = ParseJson(Body))
	{
		Json->TryGetNumberField(TEXT("coins_earned"), Earned);
		Json->TryGetNumberField(TEXT("coins_balance"), Balance);
		Json->TryGetBoolField(TEXT("new_highscore"), bHighscore);
	}
	// Potje is klaar: het token werkt niet nog een keer.
	if (USpprApiSubsystem* Api = USpprApiSubsystem::Get(WorldContext.Get()))
	{
		Api->GameToken.Reset();
	}
	Finish(true, Earned, Balance, bHighscore, FString());
}

void USpprSendScore::Finish(bool bSuccess, int32 Earned, int32 Balance, bool bHighscore, const FString& Error)
{
	(bSuccess ? Success : Failed).Broadcast(Earned, Balance, bHighscore, Error);
	SetReadyToDestroy();
}
