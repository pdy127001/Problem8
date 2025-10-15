// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaperPlane.generated.h"

class UCapsuleComponent;
class USphereComponent;
UCLASS()
class PROBLEM8_API APaperPlane : public AActor
{
	GENERATED_BODY()
	
public:
	// Sets default values for this actor's properties
	APaperPlane();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UCapsuleComponent* CapsuleComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	USphereComponent* SphereComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Circle|Chanel")
	float CurrentAngle = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Circle|Chanel")
	float AngularSpeed = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Circle|Chanel")
	FVector CircleCenter;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Circle|Chanel")
	float Radius = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Circle|Chanel")
	FRotator Inclination;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Detection")
	float DetectionRange = 50.0f;
	FVector CurrentVelocity = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Circle|Chanel")
	float MaxSpeed = 600.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Circle|Chanel")
	float MaxForce = 200.f;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Boids")
	float WeightSeparation = 10.0f;//분리가중치
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Boids")
	float SeparationRadius = 300.0f;//분리가 적용되는거리 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Boids")
	float WeightAlignment = 1.0f;//응집가중치
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Boids")
	float WeightCohesion = 1.0f;//정렬가중치
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Boids")
	float AvoidanceRadius = 300.0f;//장애물 회피가 적용되는 거리
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Boids")
	float WeightAvoidance = 10.0f;//장애물 회피 가중치
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float Damage = 10.0f;

	bool bHasDamagedPlayer;
	// 최종 이동 처리 함수
	void Move(float DeltaTime);
	void CheckOverlapDamage();
	// 개별 행동 규칙
	FVector ComputeSeparation(const TArray<AActor*>& Neighbors);   // 분리 (Separation)
	//FVector ComputeCohesion(const TArray<AActor*>& Neighbors);     // 응집 (Cohesion)
	//FVector ComputeAlignment(const TArray<AActor*>& Neighbors);    // 정렬 (Alignment)
	//FVector ComputeAvoidance(const TArray<AActor*>& Neighbors);    // 장애물 회피 (Obstacle Avoidance)
	//FVector ComputePathFollow(const TArray<AActor*>& Neighbors);   // 경로 추적 (Path Following - 원형경로 등)
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

