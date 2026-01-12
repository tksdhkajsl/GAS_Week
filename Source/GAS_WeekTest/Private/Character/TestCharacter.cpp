// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/TestCharacter.h"
#include "EnhancedInputComponent.h"
#include "AbilitySystemComponent.h"
#include "GAS/GASEnums.h"
#include "GAS/AttributeSet/PlayerAttributeSet.h"
#include "UI/PlayerHUDWidget.h"


ATestCharacter::ATestCharacter()
{
 	
	PrimaryActorTick.bCanEverTick = true;

	// 컴포넌트 생성
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));

	PlayerAttributeSet = CreateDefaultSubobject<UPlayerAttributeSet>(TEXT("PlayerAttributeSet"));
}

// Called when the game starts or when spawned
void ATestCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);

		if (FireBallClass)
		{
			AbilitySystemComponent->GiveAbility(
				FGameplayAbilitySpec(
					FireBallClass,
					1,
					static_cast<int32>(EAbilityInputID::FireBall),
					this
				)
			);
		}
	}
	
}

// Called every frame
void ATestCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ATestCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInput)
	{
		EnhancedInput->BindAction(IA_Fire, ETriggerEvent::Started, this, &ATestCharacter::OnAbilityPress);
	}

}

void ATestCharacter::OnAbilityPress()
{
	if (AbilitySystemComponent && FireBallClass)
	{
		// 1. FireBallClass
		FGameplayAbilitySpec* Spec = AbilitySystemComponent->FindAbilitySpecFromClass(FireBallClass);

		// 2. 해당 어빌리티가 존재한다면 실행
		if (Spec)
		{
			AbilitySystemComponent->TryActivateAbility(Spec->Handle);
		}
	}
}

