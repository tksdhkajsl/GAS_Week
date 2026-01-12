// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TestCharacterController.generated.h"


class UPlayerHUDWidget;

UCLASS()
class GAS_WEEKTEST_API ATestCharacterController : public APlayerController
{
	GENERATED_BODY()
	
protected:
    virtual void BeginPlay() override;

public:
    // 에디터에서 WBP_Main_Widget을 넣을 변수
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UPlayerHUDWidget> HUDWidgetClass;

    // 생성된 위젯을 저장할 포인터
    UPROPERTY()
    TObjectPtr<UPlayerHUDWidget> HUDWidget;
};
