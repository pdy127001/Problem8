// Fill out your copyright notice in the Description page of Project Settings.


#include "P8_GameState.h"
#include "Kismet/GameplayStatics.h"
#include "SpawnVolume.h"
#include "P8_PlayerController.h"
#include "CoinItem.h"
#include "P8_GameInstance.h"
#include "Components/TextBlock.h"
#include "BluePrint/UserWidget.h"
AP8_GameState::AP8_GameState()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	Score = 0;
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	WaveDuration = 20.0f;
	MaxWaves = 3;
	CurrentLevelIndex = 0;
	MaxLevels = 3;
	CurrentWaves = 0;
}

void AP8_GameState::BeginPlay()
{
	Super::BeginPlay();
	StartLevel();
	GetWorldTimerManager().SetTimer(
		HUDUpdateTimerHandle,
		this,
		&AP8_GameState::UpdateHUD,
		0.1f,
		true
	);
}
void AP8_GameState::Tick(float DeltaTime)//각자의 클래스에서 angle을 업데이트하면 각자 서로 다른 지점을 향해 응집하기때문에 군집이 되지않아 글로벌에서 angle을 관리해야됨->너무 비효율적인것 같아서 방법 모색중
{
	Super::Tick(DeltaTime);
	GlobalAngle += DeltaTime * 1.0f; 
	if (GlobalAngle > 2 * PI)
		GlobalAngle -= 2 * PI;
}
int32 AP8_GameState::GetScore() const
{
	return Score;
}

void AP8_GameState::AddScore(int32 Amount)
{
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UP8_GameInstance* P8_GameInstance = Cast<UP8_GameInstance>(GameInstance);
		if (P8_GameInstance) {
			P8_GameInstance->AddToScore(Amount);
		}
	}

}

void AP8_GameState::StartLevel()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AP8_PlayerController* P8_PlayerController = Cast<AP8_PlayerController>(PlayerController))
		{
			P8_PlayerController->ShowGameHUD();
		}
	}

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UP8_GameInstance* P8_GameInstance = Cast<UP8_GameInstance>(GameInstance);
		if (P8_GameInstance) {
			CurrentLevelIndex = P8_GameInstance->CurrentLevelIndex;
		}
	}
	
	StartWave();
}
void AP8_GameState::StartWave()
{

	// 스테이지 시작 시, 현재 스테이지 코인 개수 초기화
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	//현재 맵에 배치된 모든 아이템을 찾아 삭제
	TArray<AActor*> ExistingItems;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABaseItem::StaticClass(), ExistingItems);//생성할 때 ExistingItems에 넣었다가 EndStage()에서 실행하는 방식도 고려중

	for (AActor* Item : ExistingItems)
	{
		if (Item && !Item->IsActorBeingDestroyed())//이미 삭제중인 것들은 제외
		{
			Item->Destroy();
		}
	}

	// 현재 맵에 배치된 모든 SpawnVolume을 찾아 웨이브에 따라 아이템  스폰
	TArray<AActor*> FoundVolumes;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);

	int32 ItemToSpawn = 20+CurrentWaves*5;//20 25 30

	for (int32 i = 0; i < ItemToSpawn; i++)
	{
		if (FoundVolumes.Num() > 0)
		{
			ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
			if (SpawnVolume)
			{
				AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();

				if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
				{
					SpawnedCoinCount++;
				}
			}
		}
	}
	if (FoundVolumes.Num() > 0)
	{
		ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);//스마트 포인터 사용이유....
		if (SpawnVolume && SpawnVolume->SpawnRandomItem())
		{
			TWeakObjectPtr<ASpawnVolume> WeakSpawnVolume = SpawnVolume;

			GetWorldTimerManager().SetTimer(
				SpawnPaperPlaneTimerHandle,
				[WeakSpawnVolume]()
				{
					if (WeakSpawnVolume.IsValid())
					{
						WeakSpawnVolume->SpawnPaperPlane();
					}
				},
				5.0f / (CurrentWaves + 1),
				true
			);
		}
	}
	////웨이브의 단계에 따라 일정시간마다 종이비행기 소환 타이머
	//if (FoundVolumes.Num() > 0)
	//{
	//	ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
	//	if (SpawnVolume)
	//	{
	//		GetWorldTimerManager().SetTimer(
	//			SpawnPaperPlaneTimerHandle,
	//			[SpawnVolume]()
	//			{
	//				SpawnVolume->SpawnPaperPlane();
	//			},
	//			5.0f / (CurrentWaves + 1),
	//			true
	//		);
	//	}
	//}
	


	// 20초 후에 OnWaveTimeUp()가 호출되도록 타이머 설정
	GetWorldTimerManager().SetTimer(
		WaveTimerHandle,
		this,
		&AP8_GameState::OnWaveTimeUp,
		WaveDuration,
		false
	);


}

void AP8_GameState::OnWaveTimeUp()
{
	// 시간이 다 되면 현재 웨이브를 종료
	EndWave();
}

void AP8_GameState::OnCoinCollected()
{
	CollectedCoinCount++;
	UpdateHUD();

		// 현재 웨이브에서 스폰된 코인을 전부 주웠다면 즉시 웨이브 종료
		if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
		{
			EndWave();
		}
}

void AP8_GameState::EndLevel()
{
	
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UP8_GameInstance* P8_GameInstance = Cast<UP8_GameInstance>(GameInstance);
		if (P8_GameInstance) {
			AddScore(Score);
			CurrentLevelIndex++;
			P8_GameInstance->CurrentLevelIndex = CurrentLevelIndex;
		}
	}
	// 모든 레벨을 다 돌았다면 게임 오버 처리
	if (CurrentLevelIndex >= MaxLevels)
	{
		OnGameOver();
		return;
	}

	// 레벨 맵 이름이 있다면 해당 맵 불러오기
	if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
	{
		UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
	}
	else
	{
		// 맵 이름이 없으면 게임오버
		OnGameOver();
	}
}

void AP8_GameState::EndWave()
{
	// 타이머 해제
	GetWorldTimerManager().ClearTimer(WaveTimerHandle);
	GetWorldTimerManager().ClearTimer(SpawnPaperPlaneTimerHandle);
	if (UGameInstance* GameInstance = GetGameInstance())//wave별로 하지말고 레벨이 변할때만 state에 최종적으로 저장해놨다가 한번에 업로드 고려중
	{
		UP8_GameInstance* P8_GameInstance = Cast<UP8_GameInstance>(GameInstance);
		if (P8_GameInstance) {
			AddScore(Score);
			CurrentWaves++;
		}
	}
	// 모든 스테이지를 다 돌았다면 게임 오버 처리
	if (CurrentWaves >= MaxWaves)
	{
		EndLevel();
		return;
	}

	//다음 스테이지 호출
	StartWave();
}
void AP8_GameState::OnGameOver()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AP8_PlayerController* P8_PlayerController = Cast<AP8_PlayerController>(PlayerController))
		{
			P8_PlayerController->SetPause(true);
			P8_PlayerController->ShowMainMenu(true);
		}
	}
	
}
void AP8_GameState::UpdateHUD()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AP8_PlayerController* P8_PlayerController = Cast<AP8_PlayerController>(PlayerController))
		{
			if (UUserWidget* HUDWidget = P8_PlayerController->GetHUDWidget())
			{
				if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Time"))))
				{
					float RemainingTime = GetWorldTimerManager().GetTimerRemaining(WaveTimerHandle);
					TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time: %.1f"), RemainingTime)));
				}
				if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Score"))))
				{

					if (UGameInstance* GameInstance = GetGameInstance())
					{
						UP8_GameInstance* P8_GameInstance = Cast<UP8_GameInstance>(GameInstance);
						if (P8_GameInstance)
						{
							ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score : %d"), P8_GameInstance->TotalScore)));
						}
					}
				}
				if (UTextBlock* LevelText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Level"))))
				{
					LevelText->SetText(FText::FromString(FString::Printf(TEXT("Level: %d"), CurrentLevelIndex+1)));
				}
				if (UTextBlock* WaveCoinText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Coin"))))
				{
					WaveCoinText->SetText(FText::FromString(FString::Printf(TEXT("Coin Collected: %d / %d"), CollectedCoinCount, SpawnedCoinCount)));
				}
				if (UTextBlock* WaveText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Wave"))))
				{
					WaveText->SetText(FText::FromString(FString::Printf(TEXT("Wave: %d"), CurrentWaves+1)));
				}
			}
		}
	}
}