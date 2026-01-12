// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/EnemyCharacter.h"
#include "AbilitySystemComponent.h"
#include "Components/WidgetComponent.h"
#include "UI/EnemyHPWidget.h"
#include "GAS/AttributeSet/EnemyAttributeSet.h"

// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));

	EnemyAttributeSet = CreateDefaultSubobject<UEnemyAttributeSet>(TEXT("EnemyAttributeSet"));

	HealthWidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthWidgetComp"));
	HealthWidgetComp->SetupAttachment(GetRootComponent());
	HealthWidgetComp->SetWidgetSpace(EWidgetSpace::Screen); 
	HealthWidgetComp->SetDrawSize(FVector2D(100.0f, 15.0f)); 
	HealthWidgetComp->SetRelativeLocation(FVector(0.0f, 0.0f, 90.0f)); 
}

UAbilitySystemComponent* AEnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}


void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (AbilitySystemComponent)
	{
		// AI의 경우 Owner와 Avatar 모두 'this(캐릭터 자신)'로 설정
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}

	if (HealthWidgetComp)
	{
		// 위젯 컴포넌트가 만든 실제 위젯 객체를 가져옴
		UEnemyHPWidget* EnemyWidget = Cast<UEnemyHPWidget>(HealthWidgetComp->GetUserWidgetObject());
		if (EnemyWidget)
		{
			// 위젯에게 정보 전달
			EnemyWidget->SetAbilitySystemComponent(AbilitySystemComponent);
		}
	}
}


