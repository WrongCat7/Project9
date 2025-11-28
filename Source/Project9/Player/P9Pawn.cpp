#include "../Player/P9Pawn.h"
#include "../Project9.h"


void AP9Pawn::BeginPlay()
{
	Super::BeginPlay();

	FString NetRoleString = Project9FunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("P9Pawn::BeginPlay() %s [%s]"), *Project9FunctionLibrary::GetNetModeString(this), *NetRoleString);
	Project9FunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}

void AP9Pawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	FString NetRoleString = Project9FunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("P9Pawn::PossessedBy() %s [%s]"), *Project9FunctionLibrary::GetNetModeString(this), *NetRoleString);
	Project9FunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}