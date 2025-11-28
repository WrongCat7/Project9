// Fill out your copyright notice in the Description page of Project Settings.


#include "../Game/P9GameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "../Player/P9PlayerController.h"

void AP9GameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PC) == true)
		{
			AP9PlayerController* CXPC = Cast<AP9PlayerController>(PC);
			if (IsValid(CXPC) == true)
			{
				FString NotificationString = InNameString + TEXT(" has joined the game.");
				CXPC->PrintChatMessageString(NotificationString);
			}
		}
	}
}
