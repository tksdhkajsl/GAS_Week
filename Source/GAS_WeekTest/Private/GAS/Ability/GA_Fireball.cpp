// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Ability/GA_Fireball.h"
#include "GAS/Cue/GCNS_Fireball_Shoot.h"
#include "Projectile/FireballProjectile.h"
#include "GameFramework/Character.h"
#include "AbilitySystemComponent.h"
#include "Character/TestCharacter.h"
#include "GameplayTagContainer.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

UGA_Fireball::UGA_Fireball()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_Fireball::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// 비용과 쿨타임 확인 및 적용
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// Shoot 큐를 재생
	ATestCharacter* PlayerCharacter = Cast<ATestCharacter>(ActorInfo->AvatarActor.Get());

	if (PlayerCharacter)
	{
		// 태그 가져오기 
		FGameplayTag ShootTag = FGameplayTag::RequestGameplayTag(FName("GameplayCue.Ability.Fireball.Shoot"));

		// 파라미터 설정 (위치 정보 등)
		FGameplayCueParameters CueParams;
		CueParams.Location = PlayerCharacter->GetActorLocation();

		// ASC를 통해 Cue 실행
		// (ActorInfo->AbilitySystemComponent는 WeakPtr이므로 Get()으로 가져옴)
		UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
		if (ASC)
		{
			ASC->ExecuteGameplayCue(ShootTag, CueParams);
		}
	}

	FGameplayTag WaitTag = FGameplayTag::RequestGameplayTag(FName("Event.Montage.Fireball"));

	UAbilityTask_WaitGameplayEvent* Task = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this,
		WaitTag,
		nullptr, 
		false,   
		false   
	);

	if (Task)
	{
		// 이벤트 OnFireballEventReceived 함수 실행
		Task->EventReceived.AddDynamic(this, &UGA_Fireball::OnFireballEventReceived);
		Task->ReadyForActivation();
	}
}

void UGA_Fireball::OnFireballEventReceived(FGameplayEventData Payload)
{
	// 3. 발사체
	if (HasAuthority(&CurrentActivationInfo))
	{
		ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo());
		if (Character && ProjectileClass)
		{
			FVector SpawnLocation = Character->GetActorLocation() + (Character->GetActorForwardVector() * 100.0f);
			FRotator SpawnRotation = Character->GetActorRotation();
			FTransform SpawnTransform(SpawnRotation, SpawnLocation);

			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = Character;
			SpawnParams.Instigator = Character;

			GetWorld()->SpawnActor<AFireballProjectile>(ProjectileClass, SpawnTransform, SpawnParams);
		}
	}
	// 4. 종료
	K2_EndAbility();
}
