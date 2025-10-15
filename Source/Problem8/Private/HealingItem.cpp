// Fill out your copyright notice in the Description page of Project Settings.


#include "HealingItem.h"
#include "P8_Character.h"

AHealingItem::AHealingItem()
{
	HealAmount = 20.0f;
	ItemType = "Healing";
}

void AHealingItem::ActivateItem(AActor* Activator)
{
	Super::ActivateItem(Activator);
    if (Activator && Activator->ActorHasTag("Player"))
    {
		if (AP8_Character* PlayerCharacter = Cast<AP8_Character>(Activator))
		{
		
			PlayerCharacter->AddHealth(HealAmount);
		}

        DestroyItem();
    }
}