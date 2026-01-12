// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Cue/GCNS_Fireball_Shoot.h"
#include "GameFramework/Character.h"
#include "GameplayTagContainer.h"
#include "Animation/AnimMontage.h"

UGCNS_Fireball_Shoot::UGCNS_Fireball_Shoot()
{
}

bool UGCNS_Fireball_Shoot::OnExecute_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const
{
	// 1. 대상 확인 
	ACharacter* Character = Cast<ACharacter>(MyTarget);
	if (Character)
	{
		// 2. 몽타주가 설정되어 있다면 재생
		if (ShootMontage)
		{
			Character->PlayAnimMontage(ShootMontage);
			return true; // 성공
		}
	}
	return false; // 실패
}