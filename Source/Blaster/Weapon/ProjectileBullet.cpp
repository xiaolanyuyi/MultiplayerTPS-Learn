// Open Game Make For CFDC

#include "ProjectileBullet.h"

#include "Blaster/Character/BlasterCharacter.h"
#include "Kismet/GameplayStatics.h"


AProjectileBullet::AProjectileBullet()
{
}

void AProjectileBullet::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (OwnerPawn)
	{
		AController* OwnerController = OwnerPawn->GetController();
		if (OwnerController && HasAuthority())
		{
			float DamageToCause = Hit.BoneName.ToString() == FString("head") ? HeadShotDamage : Damage;
			UGameplayStatics::ApplyDamage(OtherActor, DamageToCause, OwnerController, this, UDamageType::StaticClass());
		}
	}
	Super::OnHit(HitComp, OtherActor, OtherComp, NormalImpulse, Hit);
}
