#include "MCPFPSCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "ProceduralSwayComponent.h"
#include "UObject/ConstructorHelpers.h"

AMCPFPSCharacter::AMCPFPSCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	bUseControllerRotationPitch = true;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
	GetCharacterMovement()->JumpZVelocity = 420.0f;
	GetCharacterMovement()->AirControl = 0.35f;

	// Camera
	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(-10.0f, 0.0f, 64.0f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	// Dedicated source component makes alignment and import into existing projects cleaner.
	WeaponSwaySource = CreateDefaultSubobject<USceneComponent>(TEXT("WeaponSwaySource"));
	WeaponSwaySource->SetupAttachment(FirstPersonCamera);
	WeaponSwaySource->SetRelativeLocation(FVector(30.0f, 15.0f, -15.0f));
	WeaponSwaySource->SetRelativeRotation(FRotator::ZeroRotator);

	// Weapon mesh - tries to load from /Game/Blueprints/SM_Axe, falls back to cube
	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	WeaponMesh->SetupAttachment(WeaponSwaySource);
	WeaponMesh->SetRelativeLocation(FVector::ZeroVector);
	WeaponMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
	WeaponMesh->SetRelativeScale3D(FVector(0.25f));
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponMesh->SetGenerateOverlapEvents(false);
	WeaponMesh->SetCastShadow(false);

	static ConstructorHelpers::FObjectFinderOptional<UStaticMesh> AxeMeshFinder(
		TEXT("/Game/Blueprints/SM_Axe.SM_Axe"));
	if (AxeMeshFinder.Succeeded())
	{
		WeaponMesh->SetStaticMesh(AxeMeshFinder.Get());
	}

	// ProceduralSway - the only C++ ActorComponent that matters
	ProceduralSway = CreateDefaultSubobject<UProceduralSwayComponent>(TEXT("ProceduralSway"));
	ProceduralSway->TargetComponent = WeaponSwaySource;
	ProceduralSway->CameraBobComponent = FirstPersonCamera;
	ProceduralSway->MovementSourceMode = EProceduralSwayMovementSourceMode::EnhancedInputAction;
	ProceduralSway->bUseProjectDefaults = true;
	ProceduralSway->bAutoApplySettingsOnBeginPlay = true;

	// Input assets - loaded from /Game/Input/ if present
	static ConstructorHelpers::FObjectFinderOptional<UInputMappingContext> MappingContextFinder(
		TEXT("/Game/Input/IMC_Default.IMC_Default"));
	if (MappingContextFinder.Succeeded())
	{
		DefaultMappingContext = MappingContextFinder.Get();
	}

	static ConstructorHelpers::FObjectFinderOptional<UInputAction> MoveActionFinder(
		TEXT("/Game/Input/IA_Move.IA_Move"));
	if (MoveActionFinder.Succeeded())
	{
		MoveAction = MoveActionFinder.Get();
		ProceduralSway->EnhancedMovementInputAction = MoveAction;
	}

	static ConstructorHelpers::FObjectFinderOptional<UInputAction> LookActionFinder(
		TEXT("/Game/Input/IA_Look.IA_Look"));
	if (LookActionFinder.Succeeded())
	{
		LookAction = LookActionFinder.Get();
	}

	static ConstructorHelpers::FObjectFinderOptional<UInputAction> JumpActionFinder(
		TEXT("/Game/Input/IA_Jump.IA_Jump"));
	if (JumpActionFinder.Succeeded())
	{
		JumpAction = JumpActionFinder.Get();
	}
}

void AMCPFPSCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Setup Enhanced Input mapping context
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
				LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				InputSubsystem->ClearAllMappings();
				if (DefaultMappingContext)
				{
					InputSubsystem->AddMappingContext(DefaultMappingContext, 0);
				}
			}
		}
	}

	if (ProceduralSway)
	{
		ProceduralSway->SetCamera(FirstPersonCamera);
		ProceduralSway->SetWeaponSwaySource(WeaponSwaySource, false);
		ProceduralSway->SetMovementSourceModeValue(EProceduralSwayMovementSourceMode::EnhancedInputAction);
		ProceduralSway->SetEnhancedMovementInputActionValue(MoveAction);
	}
}

void AMCPFPSCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInputComponent)
	{
		return;
	}

	if (MoveAction)
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMCPFPSCharacter::HandleMove);
	}

	if (LookAction)
	{
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMCPFPSCharacter::HandleLook);
	}

	if (JumpAction)
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	}
}

void AMCPFPSCharacter::HandleMove(const FInputActionValue& Value)
{
	const FVector2D MoveValue = Value.Get<FVector2D>();
	if (!Controller || MoveValue.IsNearlyZero())
	{
		return;
	}

	const FRotator ControlRotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.0f, ControlRotation.Yaw, 0.0f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MoveValue.Y);
	AddMovementInput(RightDirection, MoveValue.X);
}

void AMCPFPSCharacter::HandleLook(const FInputActionValue& Value)
{
	const FVector2D LookValue = Value.Get<FVector2D>();
	if (LookValue.IsNearlyZero())
	{
		return;
	}

	AddControllerYawInput(LookValue.X);
	AddControllerPitchInput(LookValue.Y);
}
