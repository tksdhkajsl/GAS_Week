// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/PlayerHUDWidget.h"
#include "GAS/AttributeSet/PlayerAttributeSet.h" 
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h" 

void UPlayerHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    
    UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn());

    if (ASC)
    {
        //마나 변경 
        ASC->GetGameplayAttributeValueChangeDelegate(UPlayerAttributeSet::GetManaAttribute())
            .AddUObject(this, &UPlayerHUDWidget::OnManaChanged);

        //최대 마나 변경 
        ASC->GetGameplayAttributeValueChangeDelegate(UPlayerAttributeSet::GetMaxManaAttribute())
            .AddUObject(this, &UPlayerHUDWidget::OnMaxManaChanged);

        //초기값 한 번 갱신 
        float Current = ASC->GetNumericAttribute(UPlayerAttributeSet::GetManaAttribute());
        float Max = ASC->GetNumericAttribute(UPlayerAttributeSet::GetMaxManaAttribute());
        UpdateMana(Current, Max);
    }
}

void UPlayerHUDWidget::UpdateMana(float CurrentValue, float MaxValue)
{
    // CurrentMana 텍스트 업데이트
    if (CurrentMana)
    {
        // 소수점 버리고 정수로 변환하여 표시 (예: "100")
        FText CurrentText = FText::AsNumber((int32)CurrentValue);
        CurrentMana->SetText(CurrentText);
    }

    // MaxMana 텍스트 업데이트
    if (MaxMana)
    {
        FText MaxText = FText::AsNumber((int32)MaxValue);
        MaxMana->SetText(MaxText);
    }

    // ManaBar 프로그레스 바 업데이트
    if (ManaBar && MaxValue > 0.0f) // 0으로 나누기 방지
    {
        float Percent = CurrentValue / MaxValue;
        ManaBar->SetPercent(Percent);
    }
}

void UPlayerHUDWidget::OnManaChanged(const FOnAttributeChangeData& Data)
{
    // 변경된 마나 값
    float NewMana = Data.NewValue;

    // 최대 마나는 ASC에서 조회
    UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn());
    if (ASC)
    {
        float Max = ASC->GetNumericAttribute(UPlayerAttributeSet::GetMaxManaAttribute());
        UpdateMana(NewMana, Max);
    }
}

void UPlayerHUDWidget::OnMaxManaChanged(const FOnAttributeChangeData& Data)
{
    float NewMax = Data.NewValue;

    UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn());
    if (ASC)
    {
        float Current = ASC->GetNumericAttribute(UPlayerAttributeSet::GetManaAttribute());
        UpdateMana(Current, NewMax);
    }
}
