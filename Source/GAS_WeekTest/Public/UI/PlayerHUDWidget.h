// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySystemInterface.h"
#include "GameplayEffectTypes.h"
#include "PlayerHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;
/**
 * 
 */
UCLASS()
class GAS_WEEKTEST_API UPlayerHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
    // UI 업데이트용 함수
    void UpdateMana(float CurrentValue, float MaxValue);

protected:
    virtual void NativeConstruct() override;

    // 마나 변경 시 호출될 콜백 함수
    void OnManaChanged(const FOnAttributeChangeData& Data);
    void OnMaxManaChanged(const FOnAttributeChangeData& Data);

protected:
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> CurrentMana = nullptr;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> MaxMana = nullptr;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> ManaBar = nullptr;
	
};
