// Fill out your copyright notice in the Description page of Project Settings.

#include "PaperPlane.h"
#include "P8_GameState.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/FloatingPawnMovement.h"

// Sets default values
APaperPlane::APaperPlane()
{
    PrimaryActorTick.bCanEverTick = true;

    CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
    SetRootComponent(CapsuleComp);
    CapsuleComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    CapsuleComp->SetCollisionResponseToAllChannels(ECR_Overlap);
    CapsuleComp->SetGenerateOverlapEvents(true);

    SphereComp = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
    SphereComp->SetupAttachment(CapsuleComp);
    SphereComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    SphereComp->SetCollisionResponseToAllChannels(ECR_Overlap);
    SphereComp->SetGenerateOverlapEvents(true);

    StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
    StaticMeshComp->SetupAttachment(CapsuleComp);
    StaticMeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Damage = 10.f;
    bHasDamagedPlayer = false;
}

void APaperPlane::BeginPlay()
{
    Super::BeginPlay();
}

// Called every frame
void APaperPlane::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    Move(DeltaTime);
    CheckOverlapDamage();
}

void APaperPlane::Move(float DeltaTime)
{
    // 주변 탐지
    TArray<AActor*> Neighbors;
    SphereComp->GetOverlappingActors(Neighbors, APaperPlane::StaticClass());

    // 각도 업데이트 
    AP8_GameState* P8_GameState = GetWorld()->GetGameState<AP8_GameState>();
    if (!P8_GameState) return;

    CurrentAngle = P8_GameState->GlobalAngle;

    FVector TargetPos;
    TargetPos.X = CircleCenter.X + Radius * FMath::Cos(CurrentAngle);
    TargetPos.Y = CircleCenter.Y + Radius * FMath::Sin(CurrentAngle);
    TargetPos.Z = CircleCenter.Z;
    TargetPos = Inclination.RotateVector(TargetPos);

    FVector Desired = (TargetPos - GetActorLocation()).GetSafeNormal() * MaxSpeed;
    FVector Steering = Desired - CurrentVelocity;
    Steering = Steering.GetClampedToMaxSize(MaxForce);
    Steering += ComputeSeparation(Neighbors) * WeightSeparation;

    CurrentVelocity += Steering * DeltaTime;
    CurrentVelocity = CurrentVelocity.GetClampedToMaxSize(MaxSpeed);

    FVector NewLocation = GetActorLocation() + CurrentVelocity * DeltaTime;
    SetActorLocation(NewLocation, false); 
    if (!CurrentVelocity.IsNearlyZero())
    {
        SetActorRotation(CurrentVelocity.Rotation());
    }

}

void APaperPlane::CheckOverlapDamage()
{
    if (bHasDamagedPlayer) return;  // 이미 한 번 데미지 줬으면 중복 방지

    TArray<AActor*> OverlappingActors;
    CapsuleComp->GetOverlappingActors(OverlappingActors);

    for (AActor* Actor : OverlappingActors)
    {
        if (Actor && Actor->ActorHasTag("Player"))
        {
            GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Red, TEXT("PaperPlane Hit Player!"));

            UGameplayStatics::ApplyDamage(
                Actor,
                Damage,
                nullptr,
                this,
                UDamageType::StaticClass()
            );

            bHasDamagedPlayer = true;  // 중복 방지
            break;
        }
    }
}

FVector APaperPlane::ComputeSeparation(const TArray<AActor*>& Neighbors)
{
    FVector SeparationForce = FVector::ZeroVector;
    int Count = 0;

    for (AActor* Actor : Neighbors)
    {
        if (Actor == this) continue;

        FVector ToMe = GetActorLocation() - Actor->GetActorLocation();
        float Dist = ToMe.Size();

        if (Dist > KINDA_SMALL_NUMBER && Dist < SeparationRadius)
        {
            SeparationForce += ToMe.GetSafeNormal() * (1.0f - Dist / SeparationRadius);
            Count++;
        }
    }

    if (Count > 0)
        SeparationForce /= Count;

    return SeparationForce;
}
