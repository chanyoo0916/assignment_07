#include "DirectControlPawn.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"

ADirectControlPawn::ADirectControlPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	// 콜리전 설정
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	RootComponent = Capsule;
	// 캡슐 콜리전 크기 설정
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetRelativeLocation(FVector(0, 0, -90));
	Mesh->SetRelativeRotation(FRotator(0, -90, 0));
	// 스프링암과 카메라 설정
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 300.f;
	SpringArm->bUsePawnControlRotation = false;
	// 카메라 설정
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	Camera->bUsePawnControlRotation = false;
}

void ADirectControlPawn::BeginPlay()
{
	Super::BeginPlay();

	// 입력 매핑 컨텍스트 추가
	if (APlayerController* PC = Cast<APlayerController>(GetController())) // 플레이어 컨트롤러 가져오기
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (InputMapping)
			{
				Subsystem->AddMappingContext(InputMapping, 0); 
			}
		}
	}
}

void ADirectControlPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADirectControlPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	// Enhanced Input 설정
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	// Enhanced Input Component로 캐스팅
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent)) 
	{// 액션 바인딩
		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADirectControlPawn::Move); // MoveAction이 Triggered될 때 Move 함수 호출
		EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ADirectControlPawn::Look); // LookAction이 Triggered될 때 Look 함수 호출
	}
}

void ADirectControlPawn::Move(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();

	// 캐릭터의 현재 회전 기준으로 이동 방향 계산
	FVector Forward = GetActorForwardVector();
	FVector Right = GetActorRightVector();

	Forward.Z = 0.f; // 수평 이동만 고려
	Right.Z = 0.f; // 수평 이동만 고려
	Forward.Normalize(); // 벡터 정규화
	Right.Normalize(); // 벡터 정규화

	FVector MoveDirection = (Forward * Input.Y + Right * Input.X).GetSafeNormal(); // 이동 방향 벡터 계산 및 정규화
	AddActorWorldOffset(MoveDirection * MoveSpeed * GetWorld()->DeltaTimeSeconds, true); // 월드 오프셋 추가 (충돌 처리 포함)
}


void ADirectControlPawn::Look(const FInputActionValue& Value)
{	// 마우스 입력 값 가져오기
	FVector2D Input = Value.Get<FVector2D>();

	// 캐릭터 회전 (Yaw만 적용)
	FRotator CurrentRotation = GetActorRotation();
	CurrentRotation.Yaw += Input.X * LookSpeed * GetWorld()->DeltaTimeSeconds;
	SetActorRotation(CurrentRotation);

	// 카메라 Pitch만 처리
	FRotator ArmRotation = SpringArm->GetRelativeRotation();
	ArmRotation.Pitch = FMath::Clamp(ArmRotation.Pitch - Input.Y * LookSpeed * GetWorld()->DeltaTimeSeconds, -80.f, 80.f);
	SpringArm->SetRelativeRotation(ArmRotation);
}