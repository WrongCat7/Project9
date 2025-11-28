#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "P9Pawn.generated.h"

UCLASS()
class PROJECT9_API AP9Pawn : public APawn
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	virtual void PossessedBy(AController* NewController) override;

};