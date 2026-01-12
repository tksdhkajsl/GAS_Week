// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotify_Static.h"
#include "GCNS_Fireball_Shoot.generated.h"

/**
 * 
 */
UCLASS()
class GAS_WEEKTEST_API UGCNS_Fireball_Shoot : public UGameplayCueNotify_Static
{
	GENERATED_BODY()

public:
	UGCNS_Fireball_Shoot();

	virtual bool OnExecute_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const override;
	
public:
	// 에디터에서 할당할 공격 모션 몽타주
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<class UAnimMontage> ShootMontage;

};
