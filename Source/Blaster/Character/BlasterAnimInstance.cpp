#include "BlasterAnimInstance.h"
#include "Blaster/Character/BlasterCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UBlasterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	BlasterCharacter = Cast<ABlasterCharacter>(TryGetPawnOwner());
	if (BlasterCharacter)
	{
		CharacterMovement = BlasterCharacter->GetCharacterMovement();
	}
}

void UBlasterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!BlasterCharacter)
	{
		BlasterCharacter = Cast<ABlasterCharacter>(TryGetPawnOwner());
		if (!BlasterCharacter) return;
		CharacterMovement = BlasterCharacter->GetCharacterMovement();
	}

	if (!CharacterMovement) return;

	GroundSpeed = BlasterCharacter->GetVelocity().Size2D();
	bIsInAir = CharacterMovement->IsFalling();
	VerticalVelocity = BlasterCharacter->GetVelocity().Z;
	bIsAccelerating = CharacterMovement->GetCurrentAcceleration().SizeSquared2D() > 0.f;
	bWeaponEquipped = BlasterCharacter->IsWeaponEquipped();
	bIsCrouching = CharacterMovement->IsCrouching();
	bAiming = BlasterCharacter->IsAiming();
	
	FRotator AimRotaion = BlasterCharacter->GetBaseAimRotation();
	FRotator MovementRotation = UKismetMathLibrary::MakeRotFromX(BlasterCharacter->GetVelocity());
	FRotator DeltaRot = UKismetMathLibrary::NormalizedDeltaRotator(MovementRotation, AimRotaion);
	DeltaRotation = FMath::RInterpTo(DeltaRotation, DeltaRot, DeltaSeconds, 15.f);
	YawOffset = DeltaRotation.Yaw;
	
	AO_Yaw = BlasterCharacter->GetAO_Yaw();
	AO_Pitch = BlasterCharacter->GetAO_Pitch();
}
