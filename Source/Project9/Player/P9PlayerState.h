// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "P9PlayerState.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT9_API AP9PlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AP9PlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

public:
	UPROPERTY(Replicated)
	FString PlayerNameString;

	UPROPERTY(Replicated)
	int32 CurrentGuessCount;

	UPROPERTY(Replicated)
	int32 MaxGuessCount;
	FString GetPlayerInfoString();

};
