// Fill out your copyright notice in the Description page of Project Settings.


#include "P8_GameMode.h"
#include "P8_Character.h"
#include "P8_PlayerController.h"
#include "P8_GameState.h"

AP8_GameMode::AP8_GameMode() 
{
	DefaultPawnClass =AP8_Character::StaticClass();
	PlayerControllerClass = AP8_PlayerController::StaticClass();
	GameStateClass = AP8_GameState::StaticClass();
}