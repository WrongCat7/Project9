// Fill out your copyright notice in the Description page of Project Settings.


#include "../Player/P9PlayerController.h"
#include "../Project9.h"
#include "../UI/P9ChatInput.h"
#include "Kismet/KismetSystemLibrary.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "../Game/P9GameModeBase.h"
#include "P9PlayerState.h"
#include "Net/UnrealNetwork.h"


AP9PlayerController::AP9PlayerController()
{
	bReplicates = true;
}

void AP9PlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() == false)
	{
		return;
	}
	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	if (IsValid(ChatInputWidgetClass) == true)
	{
		ChatInputWidgetInstance = CreateWidget<UP9ChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance) == true)
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}
	if (IsValid(NotificationTextWidgetClass) == true)
	{
		NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
		if (IsValid(NotificationTextWidgetInstance) == true)
		{
			NotificationTextWidgetInstance->AddToViewport();
		}
	}
}

void AP9PlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	Project9FunctionLibrary::MyPrintString(this, InChatMessageString, 10.f);
}
void AP9PlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	if (IsLocalController() == true)
	{
		AP9PlayerState* P9PS = GetPlayerState<AP9PlayerState>();
		if (IsValid(P9PS) == true)
		{
			FString CombinedMessageString = P9PS->GetPlayerInfoString() + TEXT(": ") + InChatMessageString;

			ServerRPCPrintChatMessageString(CombinedMessageString);
		}
	}
}

void AP9PlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}

void AP9PlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		AP9GameModeBase* P9GM = Cast<AP9GameModeBase>(GM);
		if (IsValid(P9GM) == true)
		{
			P9GM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}

void AP9PlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, NotificationText);
}