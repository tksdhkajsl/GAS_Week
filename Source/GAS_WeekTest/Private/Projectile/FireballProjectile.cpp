// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile/FireballProjectile.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "NiagaraComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"


AFireballProjectile::AFireballProjectile()
{
 	
	PrimaryActorTick.bCanEverTick = false;

	// 1. 충돌체 생성 및 설정
	SphereComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	SetRootComponent(SphereComp);
	SphereComp->InitSphereRadius(15.0f); 
	SphereComp->SetCollisionProfileName(TEXT("OverlapAllDynamic")); //충돌 방지

	// 2. 무브먼트 생성 및 설정
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = SphereComp;
	ProjectileMovement->InitialSpeed = 1500.0f; // 초기 속도
	ProjectileMovement->MaxSpeed = 1500.0f;     // 최대 속도
	ProjectileMovement->bRotationFollowsVelocity = true; // 날아가는 방향으로 회전
	ProjectileMovement->ProjectileGravityScale = 0.0f;   // 중력 0 

	// 3. 나이아가라 이펙트 컴포넌트 생성
	EffectComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("EffectComp"));
	EffectComp->SetupAttachment(RootComponent);

}


void AFireballProjectile::BeginPlay()
{
	Super::BeginPlay();

	SetLifeSpan(3.0f);

	// 충돌 델리게이트
	if (SphereComp)
	{
		SphereComp->OnComponentBeginOverlap.AddDynamic(this, &AFireballProjectile::OnOverlapBegin);
	}
	
}

void AFireballProjectile::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	if (!OtherActor || OtherActor == this || OtherActor == GetInstigator())
	{
		return;
	}

	// 충돌 확인 로그
	UE_LOG(LogTemp, Warning, TEXT("Fireball Hit: %s"), *GetNameSafe(OtherActor));

	//ASC 가져오기
	UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetInstigator());
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor);

	if (!SourceASC)
	{
		UE_LOG(LogTemp, Error, TEXT("Source ASC is missing!"));
		Destroy();
		return;
	}

	if (!TargetASC)
	{
		// 오브젝트 충돌
		UE_LOG(LogTemp, Warning, TEXT("Target has no ASC (Not an Enemy?)"));
		Destroy();
		return;
	}

	//GAS 이펙트 적용 로직
	FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();
	ContextHandle.AddSourceObject(this);

	//  데미지 적용 (GE_Fireball_Damage)
	if (DamageEffectClass)
	{
		FGameplayEffectSpecHandle DamageSpec = SourceASC->MakeOutgoingSpec(DamageEffectClass, 1.0f, ContextHandle);
		if (DamageSpec.IsValid())
		{
			SourceASC->ApplyGameplayEffectSpecToTarget(*DamageSpec.Data.Get(), TargetASC);
			UE_LOG(LogTemp, Warning, TEXT("Applied Damage Effect!"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("DamageEffectClass is None! Check BP_FireballProjectile!"));
	}

	// 화상 상태 적용 (GE_Burn)
	if (DebuffEffectClass)
	{
		FGameplayEffectSpecHandle DebuffSpec = SourceASC->MakeOutgoingSpec(DebuffEffectClass, 1.0f, ContextHandle);
		if (DebuffSpec.IsValid())
		{
			SourceASC->ApplyGameplayEffectSpecToTarget(*DebuffSpec.Data.Get(), TargetASC);
			UE_LOG(LogTemp, Warning, TEXT("Applied Burn Effect!"));
		}
	}

	// 4. 발사체 삭제
	Destroy();
}



