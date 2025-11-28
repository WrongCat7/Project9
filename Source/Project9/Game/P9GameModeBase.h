// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "P9GameModeBase.generated.h"

/**
 * 
 */
class AP9PlayerController;
UCLASS()
class PROJECT9_API AP9GameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	virtual void OnPostLogin(AController* NewPlayer) override;

	FString GenerateSecretNumber();

	bool IsGuessNumberString(const FString& InNumberString);

	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);

	virtual void BeginPlay() override;

	void PrintChatMessageString(AP9PlayerController* InChattingPlayerController, const FString& InChatMessageString);

	void IncreaseGuessCount(AP9PlayerController* InChattingPlayerController);

	void ResetGame();

	void JudgeGame(AP9PlayerController* InChattingPlayerController, int InStrikeCount);

protected:
	FString SecretNumberString;

	TArray<TObjectPtr<AP9PlayerController>> AllPlayerControllers;
};
