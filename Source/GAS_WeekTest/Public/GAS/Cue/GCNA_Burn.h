// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotify_Actor.h"
#include "GCNA_Burn.generated.h"

/**
 * 
 */
UCLASS()
class GAS_WEEKTEST_API AGCNA_Burn : public AGameplayCueNotify_Actor
{
	GENERATED_BODY()
	
public:
	AGCNA_Burn();

protected:
	// 태그가 활성화되면 호출 (이펙트 켜기)
	virtual bool OnActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) override;

	// 태그가 사라지면 호출 (이펙트 끄기 & 삭제)
	virtual bool OnRemove_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) override;

public:
	// 나이아가라 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<class UNiagaraComponent> NiagaraComponent;
};
