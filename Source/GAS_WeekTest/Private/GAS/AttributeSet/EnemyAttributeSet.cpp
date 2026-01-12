// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AttributeSet/EnemyAttributeSet.h"
#include "GameplayEffectExtension.h"

UEnemyAttributeSet::UEnemyAttributeSet()
{
	// 초기값 설정 
	InitHealth(100.0f);
	InitMaxHealth(100.0f);
}

void UEnemyAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	// 체력이 변했을 때 로직 (0 ~ Max 사이로 가두기)
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));

		// (선택사항) 체력이 0이 되면 사망 처리 로직 호출
		if (GetHealth() <= 0.0f)
		{
			if (AActor* AvatarActor = Data.Target.GetAvatarActor())
			{
				// 사망 로그 출력
				UE_LOG(LogTemp, Warning, TEXT("적 사망!"));

				// 적 캐릭터 삭제 (Destroy)
				AvatarActor->Destroy();
			}
		}
	}
}
