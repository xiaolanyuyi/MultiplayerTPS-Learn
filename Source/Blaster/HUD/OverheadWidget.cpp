// Open Game Make For CFDC


#include "OverheadWidget.h"
#include "Components/TextBlock.h"

void UOverheadWidget::SetDisplayText(FString TextToDisplay)
{
	if (DisplayText)
	{
		DisplayText->SetText(FText::FromString(TextToDisplay));
	}
}

static FString GetNetRoleString(ENetRole Role)
{
	switch (Role)
	{
	case ENetRole::ROLE_None:
		return "None";
	case ENetRole::ROLE_SimulatedProxy:
		return "Simulated Proxy";
	case ENetRole::ROLE_AutonomousProxy:
		return "Autonomous Proxy";
	case ENetRole::ROLE_Authority:
		return "Authority";
	default:
		return "Unknown";
	}
}

void UOverheadWidget::ShowPlayerNetRole(APawn* InPawn)
{
	ENetRole LocalRole = InPawn->GetLocalRole();
	ENetRole RemoteRole = InPawn->GetRemoteRole();

	FString LocalRoleString = FString::Printf(
		TEXT("Local Role: %s | Remote Role: %s"),
		*GetNetRoleString(LocalRole), *GetNetRoleString(RemoteRole));
	SetDisplayText(LocalRoleString);
}

void UOverheadWidget::NativeDestruct()
{
	RemoveFromParent();
	Super::NativeDestruct();
}
