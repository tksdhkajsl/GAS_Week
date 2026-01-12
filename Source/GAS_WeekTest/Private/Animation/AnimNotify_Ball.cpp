// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/AnimNotify_Ball.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

UAnimNotify_Ball::UAnimNotify_Ball()
{
	EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Montage.Fireball"));
}

void UAnimNotify_Ball::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (MeshComp && MeshComp->GetOwner())
	{
		// Owner의 ASC를 찾아서 이벤트를 보냄
		UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MeshComp->GetOwner());
		if (ASC)
		{
			
			FGameplayEventData Payload;
			Payload.EventTag = EventTag;

			// GAS 시스템에 이벤트 정보 전달
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(MeshComp->GetOwner(), EventTag, Payload);
		}
	}
}
