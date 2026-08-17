// Open Game Make For CFDC

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/NetSerialization.h"
#include "Blaster/HUD/CFDCHUD.h"
#include "CombatComponent.generated.h"

class ABlasterPlayerController;
class AWeapon;


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCombatComponent();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	friend class ABlasterCharacter;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
				  FActorComponentTickFunction* ThisTickFunction) override;
	
	void EquipWeapon(AWeapon* WeaponToEquip);
	void FireButtonPressed(bool bPressed);
protected:
	virtual void BeginPlay() override;
	void SetAiming(bool bIsAiming); 
	
	UFUNCTION(Server, Reliable)
	void ServerSetAiming(bool bIsAiming);
	
	UFUNCTION()
	void OnRep_EquippedWeapon();

	UFUNCTION(Server, Reliable)
	void ServerFire(const FVector_NetQuantize& TraceHitTarget);
	
	UFUNCTION(NetMulticast, Reliable)
	void MulticastFire(const FVector_NetQuantize& TraceHitTarget);
	
	void TraceUnderCrosshairs(FHitResult& TraceHitResult);
	
	void SetHUDCrosshairs(float DeltaTime);
private:
	UPROPERTY(ReplicatedUsing = OnRep_EquippedWeapon)
	TObjectPtr<AWeapon> EquippedWeapon;
	
	UPROPERTY()
	TObjectPtr<ABlasterCharacter> Character;
	
	UPROPERTY()
	TObjectPtr<ABlasterPlayerController> Controller;
	
	UPROPERTY()
	TObjectPtr<ACFDCHUD> HUD;
	
	/**
	* HUD 与准星
	*/
	// 传给 HUD 的准星数据包（贴图、扩散、颜色）
	FHUDPackage HUDPackage;
	// 移动速度因子：[0, MaxWalkSpeed] 映射到 [0, 1]，速度越快准星扩散越大
	float CrosshairVelocityFactor;
	// 空中因子：掉落时增大扩散，落地后收拢
	float CrosshairInAirFactor;
	// 瞄准因子：瞄准时收拢准星
	float CrosshairAimFactor;
	// 射击因子：开枪瞬间置为 0.75，随后逐渐衰减
	float CrosshairShootingFactor;

	// 准星射线命中点（本地控制端每帧由 TraceUnderCrosshairs 更新）
	FVector HitTarget;
	
	/**
	* Aiming and FOV
	*/
	// 未瞄准时的视场角；BeginPlay 时从相机获取
	float DefaultFOV;

	float CurrentFOV;

	UPROPERTY(EditAnywhere, Category = Combat)
	float ZoomInterpSpeed = 20.f;

	void InterpFOV(float DeltaTime);
	
	UPROPERTY(Replicated)
	bool bAiming;
	
	UPROPERTY(EditAnywhere)
	float BaseWalkSpeed;
	
	UPROPERTY(EditAnywhere)
	float AimWalkSpeed;

	bool bFireButtonPressed;
};
