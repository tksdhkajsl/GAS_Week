// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Calculation/ExecCalc_FireballDamage.h"
#include "GAS/AttributeSet/EnemyAttributeSet.h"
#include "AbilitySystemComponent.h"

// 캡처할 속성 정의 (Health를 깎아야 하므로)
struct FireballDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(Health);

	FireballDamageStatics()
	{
		// 대상(Target)의 Health를 캡처
		DEFINE_ATTRIBUTE_CAPTUREDEF(UEnemyAttributeSet, Health, Target, false);
	}
};

static const FireballDamageStatics& DamageStatics()
{
	static FireballDamageStatics DStatics;
	return DStatics;
}

UExecCalc_FireballDamage::UExecCalc_FireballDamage()
{
	RelevantAttributesToCapture.Add(DamageStatics().HealthDef);
}

void UExecCalc_FireballDamage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	// 1. 필요한 정보 가져오기
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	AActor* TargetActor = TargetASC ? TargetASC->GetAvatarActor() : nullptr;

	// 2. 기본 데미지 설정 (10)
	float Damage = 10.0f;

	// 3. 조건부 로직: 타겟에게 'Debuff.Burn' 태그가 있는가?
	// (Tag 확인을 위해 TargetASC 사용)
	if (TargetASC && TargetASC->HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(FName("Debuff.Burn"))))
	{
		Damage *= 2.0f; // 있으면 2배
	}

	UE_LOG(LogTemp, Warning, TEXT("ExecCalc Running! Target: %s"), *GetNameSafe(TargetASC ? TargetASC->GetAvatarActor() : nullptr));

	// 4. 최종 값을 Health에 적용 (Add는 더하기이므로 데미지는 음수로 적용)
	// Health = Health + (-Damage)
	OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(DamageStatics().HealthProperty, EGameplayModOp::Additive, -Damage));
}

