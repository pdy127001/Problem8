// Fill out your copyright notice in the Description page of Project Settings.


#include "P8_GameInstance.h"

UP8_GameInstance::UP8_GameInstance()
{
	TotalScore = 0;
	CurrentLevelIndex = 0;
}

void UP8_GameInstance::AddToScore(int32 Amount)
{
	TotalScore += Amount;
	UE_LOG(LogTemp, Warning, TEXT("Total Score Updated: %d"), TotalScore);
}