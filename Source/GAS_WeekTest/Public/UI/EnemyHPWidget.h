// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySystemComponent.h"
#include "GAS/AttributeSet/EnemyAttributeSet.h"
#include "EnemyHPWidget.generated.h"

/**
 * 
 */
UCLASS()
class GAS_WEEKTEST_API UEnemyHPWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void SetAbilitySystemComponent(UAbilitySystemComponent* InASC);

protected:
	void OnHealthChanged(const FOnAttributeChangeData& Data);
	void OnMaxHealthChanged(const FOnAttributeChangeData& Data);

	void UpdateHealthBar();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UProgressBar> HealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> CurrentHealth = nullptr;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> MaxHealth = nullptr;

	float CurrentHealthValue = 0.0f;
	float MaxHealthValue = 1.0f;

};
