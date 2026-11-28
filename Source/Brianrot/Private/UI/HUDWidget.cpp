// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUDWidget.h"
#include <Components/Image.h>

UHUDWidget::UHUDWidget(const FObjectInitializer& ObjectInitializer)
	: UUserWidget(ObjectInitializer) {}

void UHUDWidget::SetLifeFull()
{
    if (!Life1 || !LifeFull)
        return;

    Life1->SetBrushFromTexture(LifeFull);
}

void UHUDWidget::SetLifeHalf()
{
    if (!Life1 || !LifeHalf)
        return;

    Life1->SetBrushFromTexture(LifeHalf);
}

void UHUDWidget::SetLifeLow()
{
    if (!Life1 || !LifeLow)
        return;

    Life1->SetBrushFromTexture(LifeLow);
}
