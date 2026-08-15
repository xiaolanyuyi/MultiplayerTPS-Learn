#include "Casing.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "Sound/SoundCue.h"

TMap<UWorld*, TArray<TWeakObjectPtr<ACasing>>> ACasing::AliveCasings;

ACasing::ACasing()
{
	PrimaryActorTick.bCanEverTick = false;

	CasingMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CasingMesh"));
	SetRootComponent(CasingMesh);
	CasingMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	CasingMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldStatic, ECollisionResponse::ECR_Block);
	CasingMesh->SetSimulatePhysics(true);
	CasingMesh->SetEnableGravity(true);
	CasingMesh->SetNotifyRigidBodyCollision(true);
	ShellEjectionImpulse = 10.0f;
	ShellLifespan = 5.0f;
	MaxShells = 50;
}

void ACasing::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	TArray<TWeakObjectPtr<ACasing>>& CasingsInWorld = AliveCasings.FindOrAdd(World);
	CasingsInWorld.RemoveAll([](const TWeakObjectPtr<ACasing>& Casing)
	{
		return !Casing.IsValid();
	});
	if (CasingsInWorld.Num() >= MaxShells)
	{
		CasingsInWorld[0]->Destroy();
	}
	CasingsInWorld.Add(this);

	CasingMesh->OnComponentHit.AddDynamic(this, &ACasing::OnHit);
	CasingMesh->AddImpulse(GetActorForwardVector() * ShellEjectionImpulse);
}

void ACasing::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	UWorld* World = GetWorld();
	if (World)
	{
		if (TArray<TWeakObjectPtr<ACasing>>* CasingsInWorld = AliveCasings.Find(World))
		{
			CasingsInWorld->Remove(this);
			if (CasingsInWorld->IsEmpty())
			{
				AliveCasings.Remove(World);
			}
		}
	}
	else
	{
		for (auto It = AliveCasings.CreateIterator(); It; ++It)
		{
			It.Value().Remove(this);
			if (It.Value().IsEmpty())
			{
				It.RemoveCurrent();
			}
		}
	}
}

void ACasing::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (ShellSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			this,
			ShellSound,
			GetActorLocation()
		);
	}
	SetLifeSpan(ShellLifespan);
}
