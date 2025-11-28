// Fill out your copyright notice in the Description page of Project Settings.


#include "../Game/P9GameModeBase.h"
#include "../Game/P9GameStateBase.h"
#include "../Player/P9PlayerController.h"
#include "EngineUtils.h"
#include "../Player/P9PlayerState.h"

void AP9GameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	AP9PlayerController* P9PlayerController = Cast<AP9PlayerController>(NewPlayer);
	if (IsValid(P9PlayerController) == true)
	{
		P9PlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));

		AllPlayerControllers.Add(P9PlayerController);

		AP9PlayerState* P9PS = P9PlayerController->GetPlayerState<AP9PlayerState>();
		if (IsValid(P9PS) == true)
		{
			P9PS->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());
		}

		AP9GameStateBase* P9GameStateBase = GetGameState<AP9GameStateBase>();
		if (IsValid(P9GameStateBase) == true)
		{
			P9GameStateBase->MulticastRPCBroadcastLoginMessage(P9PS->PlayerNameString);
		}
	}
}

void AP9GameModeBase::BeginPlay()
{
	Super::BeginPlay();

	SecretNumberString = GenerateSecretNumber();
}

FString AP9GameModeBase::GenerateSecretNumber()
{
	TArray<int32> Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}

	FMath::RandInit(FDateTime::Now().GetTicks());
	Numbers = Numbers.FilterByPredicate([](int32 Num) { return Num > 0; });

	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}

	return Result;
}

bool AP9GameModeBase::IsGuessNumberString(const FString& InNumberString)
{
	bool bCanPlay = false;

	do {

		if (InNumberString.Len() != 3)
		{
			break;
		}

		bool bIsUnique = true;
		TSet<TCHAR> UniqueDigits;
		for (TCHAR C : InNumberString)
		{
			if (FChar::IsDigit(C) == false || C == '0')
			{
				bIsUnique = false;
				break;
			}

			UniqueDigits.Add(C);
		}

		if (bIsUnique == false)
		{
			break;
		}

		bCanPlay = true;

	} while (false);

	return bCanPlay;
}

FString AP9GameModeBase::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if (InSecretNumberString[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		else
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar))
			{
				BallCount++;
			}
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void AP9GameModeBase::PrintChatMessageString(AP9PlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	FString ChatMessageString = InChatMessageString;
	int Index = InChatMessageString.Len() - 3;
	FString GuessNumberString = InChatMessageString.RightChop(Index);
	if (IsGuessNumberString(GuessNumberString) == true)
	{
		FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);

		IncreaseGuessCount(InChattingPlayerController);

		for (TActorIterator<AP9PlayerController> It(GetWorld()); It; ++It)
		{
			AP9PlayerController* P9PlayerController = *It;
			if (IsValid(P9PlayerController) == true)
			{
				FString CombinedMessageString = InChatMessageString + TEXT(" -> ") + JudgeResultString;
				P9PlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
				int32 StrikeCount = FCString::Atoi(*JudgeResultString.Left(1));
				JudgeGame(InChattingPlayerController, StrikeCount);
			}
		}
	}
	else
	{
		for (TActorIterator<AP9PlayerController> It(GetWorld()); It; ++It)
		{
			AP9PlayerController* P9PlayerController = *It;
			if (IsValid(P9PlayerController) == true)
			{
				P9PlayerController->ClientRPCPrintChatMessageString(InChatMessageString);
			}
		}
	}
}
void AP9GameModeBase::IncreaseGuessCount(AP9PlayerController* InChattingPlayerController)
{
	AP9PlayerState* P9PS = InChattingPlayerController->GetPlayerState<AP9PlayerState>();
	if (IsValid(P9PS) == true)
	{
		P9PS->CurrentGuessCount++;
	}
}
void AP9GameModeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();

	for (const auto& P9PlayerController : AllPlayerControllers)
	{
		AP9PlayerState* P9PS = P9PlayerController->GetPlayerState<AP9PlayerState>();
		if (IsValid(P9PS) == true)
		{
			P9PS->CurrentGuessCount = 0;
		}
	}
}

void AP9GameModeBase::JudgeGame(AP9PlayerController* InChattingPlayerController, int InStrikeCount)
{
	if (3 == InStrikeCount)
	{
		AP9PlayerState* P9PS = InChattingPlayerController->GetPlayerState<AP9PlayerState>();
		for (const auto& P9PlayerController : AllPlayerControllers)
		{
			if (IsValid(P9PS) == true)
			{
				FString CombinedMessageString = P9PS->PlayerNameString + TEXT(" has won the game.");
				P9PlayerController->NotificationText = FText::FromString(CombinedMessageString);

				ResetGame();
			}
		}
	}
	else
	{
		bool bIsDraw = true;
		for (const auto& P9PlayerController : AllPlayerControllers)
		{
			AP9PlayerState* P9PS = P9PlayerController->GetPlayerState<AP9PlayerState>();
			if (IsValid(P9PS) == true)
			{
				if (P9PS->CurrentGuessCount < P9PS->MaxGuessCount)
				{
					bIsDraw = false;
					break;
				}
			}
		}

		if (true == bIsDraw)
		{
			for (const auto& P9PlayerController : AllPlayerControllers)
			{
				P9PlayerController->NotificationText = FText::FromString(TEXT("Draw..."));

				ResetGame();
			}
		}
	}
}