// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "GameplayTagContainer.h"
#include "AnimNotify_Ball.generated.h"

/**
 * 
 */
UCLASS()
class GAS_WEEKTEST_API UAnimNotify_Ball : public UAnimNotify
{
	GENERATED_BODY()
	
public:
	UAnimNotify_Ball();

	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

protected:
	// 에디터에서 설정할 이벤트 태그 (Event.Montage.Fireball)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GAS")
	FGameplayTag EventTag;
};
