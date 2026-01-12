// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/EnemyHPWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UEnemyHPWidget::SetAbilitySystemComponent(UAbilitySystemComponent* InASC)
{
	if (InASC)
	{
		// 델리게이트 연결
		InASC->GetGameplayAttributeValueChangeDelegate(UEnemyAttributeSet::GetHealthAttribute())
			.AddUObject(this, &UEnemyHPWidget::OnHealthChanged);

		InASC->GetGameplayAttributeValueChangeDelegate(UEnemyAttributeSet::GetMaxHealthAttribute())
			.AddUObject(this, &UEnemyHPWidget::OnMaxHealthChanged);

		// 초기값 가져오기
		CurrentHealthValue = InASC->GetNumericAttribute(UEnemyAttributeSet::GetHealthAttribute());
		MaxHealthValue = InASC->GetNumericAttribute(UEnemyAttributeSet::GetMaxHealthAttribute());

		UpdateHealthBar();
	}
}

void UEnemyHPWidget::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	CurrentHealthValue = Data.NewValue;
	UpdateHealthBar();
}

void UEnemyHPWidget::OnMaxHealthChanged(const FOnAttributeChangeData& Data)
{
	MaxHealthValue = Data.NewValue;
	UpdateHealthBar();
}

void UEnemyHPWidget::UpdateHealthBar()
{
	// 프로그레스 바 업데이트
	if (HealthBar && MaxHealthValue > 0.0f)
	{
		float Percent = CurrentHealthValue / MaxHealthValue;
		HealthBar->SetPercent(Percent);
	}

	// 현재 체력 텍스트 업데이트
	if (CurrentHealth)
	{
		
		FText CurrentText = FText::AsNumber((int32)CurrentHealthValue);
		CurrentHealth->SetText(CurrentText);
	}

	// 3. 최대 체력 텍스트 업데이트
	if (MaxHealth)
	{
		
		FText MaxText = FText::AsNumber((int32)MaxHealthValue);
		MaxHealth->SetText(MaxText);
	}
}
