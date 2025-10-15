// Fill out your copyright notice in the Description page of Project Settings.


#include "P8_Character.h"
#include "P8_PlayerController.h"
#include "P8_GameState.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/TextBlock.h"
// Sets default values
AP8_Character::AP8_Character()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArmComp->SetupAttachment(RootComponent);
    SpringArmComp->TargetArmLength = 300.0f;
    SpringArmComp->bUsePawnControlRotation = true;
    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
    CameraComp->bUsePawnControlRotation = false;
    OverheadWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverheadWidget"));
    OverheadWidget->SetupAttachment(GetMesh());
    OverheadWidget->SetWidgetSpace(EWidgetSpace::Screen);
    NormalSpeed = 600.0f;
    SprintSpeedMultiplier = 1.5f;
    SprintSpeed = NormalSpeed * SprintSpeedMultiplier;

    GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;

    MaxHealth = 100.0f;
    Health = MaxHealth;
}

// Called when the game starts or when spawned
void AP8_Character::BeginPlay()
{
	Super::BeginPlay();
    UpdateOverheadHP();
}

// Called every frame
void AP8_Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AP8_Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
        if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
        {
            if (AP8_PlayerController* PlayerController = Cast<AP8_PlayerController>(GetController()))
            {
                if (PlayerController->MoveAction)
                {
                    EnhancedInput->BindAction(
                        PlayerController->MoveAction,
                        ETriggerEvent::Triggered,
                        this,
                        &AP8_Character::Move
                    );
                }

                if (PlayerController->JumpAction)
                {
                    // IA_Jump 액션 키를 "키를 누르고 있는 동안" StartJump() 호출
                    EnhancedInput->BindAction(
                        PlayerController->JumpAction,
                        ETriggerEvent::Triggered,
                        this,
                        &AP8_Character::StartJump
                    );

                    // IA_Jump 액션 키에서 "손을 뗀 순간" StopJump() 호출
                    EnhancedInput->BindAction(
                        PlayerController->JumpAction,
                        ETriggerEvent::Completed,
                        this,
                        &AP8_Character::StopJump
                    );
                }

                if (PlayerController->LookAction)
                {
                    // IA_Look 액션 마우스가 "움직일 때" Look() 호출
                    EnhancedInput->BindAction(
                        PlayerController->LookAction,
                        ETriggerEvent::Triggered,
                        this,
                        &AP8_Character::Look
                    );
                }

                if (PlayerController->SprintAction)
                {
                    // IA_Sprint 액션 키를 "누르고 있는 동안" StartSprint() 호출
                    EnhancedInput->BindAction(
                        PlayerController->SprintAction,
                        ETriggerEvent::Triggered,
                        this,
                        &AP8_Character::StartSprint
                    );
                    // IA_Sprint 액션 키에서 "손을 뗀 순간" StopSprint() 호출
                    EnhancedInput->BindAction(
                        PlayerController->SprintAction,
                        ETriggerEvent::Completed,
                        this,
                        &AP8_Character::StopSprint
                    );
                }
            }
        }
}

void AP8_Character::Move(const FInputActionValue& value)
{
    if (!Controller) return;
    const FVector2D MoveInput = value.Get<FVector2D>();
    if (!FMath::IsNearlyZero(MoveInput.X))
    {
        AddMovementInput(GetActorForwardVector(), MoveInput.X);
    }

    if (!FMath::IsNearlyZero(MoveInput.Y))
    {
        AddMovementInput(GetActorRightVector(), MoveInput.Y);
    }
}

void AP8_Character::StartJump(const FInputActionValue& value)
{
    if (value.Get<bool>())
    {
        Jump();
    }
}

void AP8_Character::StopJump(const FInputActionValue& value)
{
    if (!value.Get<bool>())
    {
        StopJumping();
    }
}

void AP8_Character::Look(const FInputActionValue& value)
{
    FVector2D LookInput = value.Get<FVector2D>();
    AddControllerYawInput(LookInput.X);
    AddControllerPitchInput(LookInput.Y);
}

void AP8_Character::StartSprint(const FInputActionValue& value)
{
    if (GetCharacterMovement())
    {
        GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
    }
}

void AP8_Character::StopSprint(const FInputActionValue& value)
{
    if (GetCharacterMovement())
    {
        GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
    }
}

float AP8_Character::GetHealth() const
{
    return Health;
}

void AP8_Character::AddHealth(float Amount)
{
    Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
    UpdateOverheadHP();
}

float AP8_Character::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

    Health = FMath::Clamp(Health - DamageAmount, 0.0f, MaxHealth);
    UE_LOG(LogTemp, Warning, TEXT("Health decreased to: %f"), Health);
    UpdateOverheadHP();
    if (Health <= 0.0f)
    {
        OnDeath();
    }

    return ActualDamage;
}

// 사망 처리 함수
void AP8_Character::OnDeath()
{
    UE_LOG(LogTemp, Error, TEXT("Character is Dead!"));
    AP8_GameState* P8_GameState = GetWorld() ? GetWorld()->GetGameState<AP8_GameState>() : nullptr;
    if (P8_GameState)
    {
        P8_GameState->OnGameOver();
    }
    // 사망 후 로직
}
void AP8_Character::UpdateOverheadHP()
{
    if (!OverheadWidget) return;

    UUserWidget* OverheadWidgetInstance = OverheadWidget->GetUserWidgetObject();
    if (!OverheadWidgetInstance) return;

    if (UTextBlock* HPText = Cast<UTextBlock>(OverheadWidgetInstance->GetWidgetFromName(TEXT("OverHeadHP"))))
    {
        HPText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), Health, MaxHealth)));
    }
}