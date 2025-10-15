// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinItem.h"
#include "P8_GameState.h"
ACoinItem::ACoinItem()
{
	PointValue = 0;
	ItemType = "DefaultCoin";
}
void ACoinItem::ActivateItem(AActor* Activator)
{
	Super::ActivateItem(Activator);
    if (Activator && Activator->ActorHasTag("Player"))
    {
		if (UWorld* World = GetWorld())
		{
			if (AP8_GameState* GameState = World->GetGameState<AP8_GameState>())
			{
				GameState->AddScore(PointValue);
				GameState->OnCoinCollected();
			}
		}

		DestroyItem();
    }
}