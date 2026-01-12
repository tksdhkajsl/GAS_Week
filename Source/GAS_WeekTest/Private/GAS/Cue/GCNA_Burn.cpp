// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Cue/GCNA_Burn.h"
#include "NiagaraComponent.h"

AGCNA_Burn::AGCNA_Burn()
{
	PrimaryActorTick.bCanEverTick = false;

	// 1. 자동 부착 및 삭제 설정 
	bAutoAttachToOwner = true;       
	bAutoDestroyOnRemove = true;   

	// 2. 기준점 씬 컴포넌트 생성
	USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot); 

	// 3. 나이아가라 컴포넌트 생성 및 루트에 부착
	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	NiagaraComponent->SetupAttachment(SceneRoot); 

	// 타이밍 제어를 위해 자동 활성화는 Off
	NiagaraComponent->bAutoActivate = false;
}

bool AGCNA_Burn::OnActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters)
{
	// 1. 부모 로직 실행 
	bool bResult = Super::OnActive_Implementation(MyTarget, Parameters);

	// 2. 붙은 직후에 위치를 강제로 끄집어 내림
	if (NiagaraComponent)
	{
		NiagaraComponent->SetRelativeLocation(FVector(0.0f, 0.0f, -60.0f));

		NiagaraComponent->Activate(true);
	}

	return bResult;
}

bool AGCNA_Burn::OnRemove_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters)
{
	// VFX 끄기
	if (NiagaraComponent)
	{
		NiagaraComponent->Deactivate();
	}

	// 부모 로직 실행 
	return Super::OnRemove_Implementation(MyTarget, Parameters);
}
