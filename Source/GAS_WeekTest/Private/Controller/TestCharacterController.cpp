// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/TestCharacterController.h"
#include "UI/PlayerHUDWidget.h"

void ATestCharacterController::BeginPlay()
{
    if (HUDWidgetClass)
    {
        // 1. 위젯 생성
        HUDWidget = CreateWidget<UPlayerHUDWidget>(this, HUDWidgetClass);

        if (HUDWidget)
        {
            // 2. 화면에 부착
            HUDWidget->AddToViewport();

            // 3. 테스트용 초기값 설정
            HUDWidget->UpdateMana(100.0f, 100.0f);
        }
    }
}
