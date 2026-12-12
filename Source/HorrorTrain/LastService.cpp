#include "LastService.h"
#include "CarriageMesh.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/Texture2D.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerInput.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Sound/SoundWave.h"
#include "UObject/ConstructorHelpers.h"

using namespace Service;

#if WITH_EDITOR
void RunServiceCheck(ALastService& Trip,APlayerController& Player);
#endif

ALastServiceMode::ALastServiceMode()
{
	DefaultPawnClass=ACommuter::StaticClass();
	HUDClass=AServiceHUD::StaticClass();
}

static ALastService* ServiceIn(UWorld* World)
{
	TActorIterator<ALastService> Found(World);
	return Found ? *Found : nullptr;
}

AServiceHUD::AServiceHUD()
{
	static ConstructorHelpers::FObjectFinder<UTexture2D> Atlas(TEXT("/Game/LastService/T_Line"));
	Cards=Atlas.Object;
}

void AServiceHUD::DrawHUD()
{
	Super::DrawHUD();
	ALastService* Trip=ServiceIn(GetWorld());
	if (!Trip || !Canvas) return;
	const float Width=Canvas->SizeX, Height=Canvas->SizeY, Unit=FMath::Min(Width/1280,Height/720);
	auto Line=[&](const FString& Words, float Center, float Y, float Size, float Opacity=1.f)
	{
		float Wide=0,Tall=0;
		UFont* Font=GEngine->GetMediumFont();
		GetTextSize(Words,Wide,Tall,Font,Unit*Size);
		const float Left=Width*Center-Wide*.5f, Top=Height*Y-Tall*.5f;
		DrawText(Words,FLinearColor(0,0,0,Opacity),Left+Unit,Top+2*Unit,Font,Unit*Size);
		DrawText(Words,FLinearColor(.93f,.9f,.76f,Opacity),Left,Top,Font,Unit*Size);
	};
	if (Trip->Phase==EJourney::Credits)
	{
		const float T=Trip->Elapsed;
		DrawRect(FLinearColor::Black,0,0,Width,Height);
		if (T>2.8f)
		{
			const float Fade=FMath::SmoothStep(2.8f,4.8f,T);
			Line(TEXT("S E V E R N A Y A      /      0 0 : 0 0"),.5f,.32f,1.05f,Fade);
			Line(TEXT("L A S T    S E R V I C E"),.5f,.415f,2.45f,Fade);
			Line(TEXT("A GAME BY LOGAN"),.5f,.555f,1.18f,Fade);
			Line(TEXT("Made with Unreal Engine"),.5f,.61f,.95f,Fade);
		}
		if (T>6) Line(TEXT("[ R ]    Take the last train again"),.5f,.8f,1.08f);
		return;
	}
	if (Trip->Keypad)
	{
		const ALastService::FKeypadLayout Layout(Width,Height);
		DrawRect(FLinearColor(0,0,0,.72f),0,0,Width,Height);
		auto Panel=[&](const FBox2D& Bounds,FLinearColor Color)
		{
			DrawRect(Color,Bounds.Min.X,Bounds.Min.Y,Bounds.GetSize().X,Bounds.GetSize().Y);
		};
		Panel(Layout.Body(),FLinearColor(.32f,.24f,.13f));
		Panel(Layout.Rect(0,0,314,456),FLinearColor(.03f,.063f,.046f));
		for (int32 Side : {-1,1}) for (int32 End : {-1,1})
			Panel(Layout.Rect(Side*142,End*215,7,7),FLinearColor(.26f,.29f,.29f));
		Panel(Layout.Rect(0,-218,92,5),FLinearColor(.91f,.06f,.025f));
		Panel(Layout.Rect(0,-173,276,74),Trip->Denied>0 ? FLinearColor(.38f,.045f,.015f) : FLinearColor(.03f,.013f,.004f));
		FString Entry;
		for (int32 I=0;I<4;I++) Entry+=(I<Trip->Digits.Len()?Trip->Digits.Mid(I,1):TEXT("_"))+FString(TEXT("  "));
		Line(Trip->Denied>0?TEXT("DENIED"):Entry,.5f,.5f-173*Unit/Height,2.1f);
		for (int32 I=0;I<12;I++)
		{
			const FBox2D Button=Layout.Button(I);
			const FVector2D Mid=Button.GetCenter();
			const FLinearColor Face=I==9?FLinearColor(.28f,.06f,.025f):I==11?FLinearColor(.035f,.15f,.15f):FLinearColor(.135f,.122f,.092f);
			Panel(Button,FLinearColor(.008f,.013f,.018f));
			Panel(FBox2D(Button.Min+FVector2D(2,2)*Unit,Button.Max-FVector2D(2,6)*Unit),Trip->KeyCursor==I?FLinearColor(.43f,.25f,.052f):Face);
			const TCHAR* Label=I==9?TEXT("DEL"):I==11?TEXT("OUT"):nullptr;
			Line(Label?FString(Label):FString::FromInt((I+1)%11),Mid.X/Width,(Mid.Y-2*Unit)/Height,Label?1.2f:1.9f);
		}
		Line(TEXT("Click a key to enter     /     Click outside to leave"),.5f,.88f,1.15f);
		Line(TEXT("0-9   Enter     Arrows + E   Select     Backspace   Delete     Tab   Leave"),.5f,.93f,1.f);
		return;
	}
	if (Trip->Age<5.5f)
	{
		const float Fade=1-FMath::SmoothStep(3.8f,5.5f,Trip->Age);
		DrawRect(FLinearColor(0,0,0,1-FMath::SmoothStep(0.f,1.4f,Trip->Age)),0,0,Width,Height);
		Line(TEXT("L A S T    S E R V I C E"),.5f,.75f,2.1f,Fade);
		Line(TEXT("SEVERNAYA     /     PLATFORM  02     /     23:58"),.5f,.805f,1,Fade);
		Line(TEXT("SEVEROGRAD, RUSSIA     /     DECEMBER 1998"),.5f,.845f,.9f,Fade);
	}
	if (Trip->CaptionTime>0) Line(Trip->Caption,.5f,.89f,1.24f,FMath::Min(1.f,Trip->CaptionTime*2));
	if (Trip->Phase==EJourney::Waiting && Trip->Age>12 && Trip->Age<20) Line(TEXT("WASD   Walk       SHIFT   Hurry       TAB   Work pass"),.5f,.925f,1);
	if (Trip->Phase==EJourney::Boarding && Trip->Elapsed>4)
	{
		const APawn* Passenger=PlayerOwner->GetPawn();
		if (Passenger)
		{
			const V ToDoor=V(Trip->DoorX,-169,0)-Passenger->GetActorLocation();
			const double Direction=V::DotProduct(ToDoor,Passenger->GetActorRightVector());
			Line(Direction>150?TEXT("Board the train   >"):Direction<-150?TEXT("<   Board the train"):TEXT("Board the train"),.5f,.8f,1.25f);
		}
	}
	if (Trip->Crawling && Trip->DangerSide!=0 && Trip->Retry<=0)
	{
		DrawRect(FLinearColor(.83f,.015f,.003f,.38f),Trip->DangerSide<0?0:Width-12*Unit,0,12*Unit,Height);
	}
	if (Trip->Blink>0) DrawRect(FLinearColor(0,0,0,Trip->Blink),0,0,Width,Height);
	if (!Trip->Prompt.IsEmpty() || Trip->AtBrake)
	{
		const FString Action=Trip->AtBrake?TEXT("Pull emergency brake"):Trip->Prompt;
		const FString Label=TEXT("[ E ]   ")+Action;
		float Wide=0,Tall=0;
		GetTextSize(Label,Wide,Tall,GEngine->GetMediumFont(),Unit*1.3f);
		DrawRect(FLinearColor(0,0,0,.78f),(Width-Wide)*.5f-18*Unit,Height*.79f-19*Unit,Wide+36*Unit,38*Unit);
		Line(Label,.5f,.79f,1.3f);
	}
	if (Trip->Phase==EJourney::Braking || Trip->Retry>0) return;
	if (PlayerOwner->IsInputKeyDown(EKeys::Tab) && Cards)
	{
		DrawRect(FLinearColor(0,0,0,.62f),0,0,Width,Height);
		DrawTexture(Cards,Width*.5f-239*Unit,Height*.5f-138*Unit,478*Unit,276*Unit,.251f,.3757f,.248f,.0611f);
		if (Trip->DoorHandle==EHandleState::Carried) Line(TEXT("Car 08    /    Brass door handle"),.5f,.75f,1.3f);
	}
}

ACommuter::ACommuter()
{
	PrimaryActorTick.bCanEverTick=true;
	GetCapsuleComponent()->InitCapsuleSize(27,88);
	GetCharacterMovement()->MaxStepHeight=19;
	GetCharacterMovement()->MaxAcceleration=1450;
	GetCharacterMovement()->BrakingDecelerationWalking=1350;
	bUseControllerRotationYaw=true;
	Camera=CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
	Camera->SetupAttachment(RootComponent);
	Camera->bUsePawnControlRotation=true;
	Camera->SetRelativeLocation(V(9,0,72));
	Camera->FieldOfView=ALastService::NormalFOV;
	FPostProcessSettings& Lens=Camera->PostProcessSettings;
	Lens.bOverride_AutoExposureMinBrightness=Lens.bOverride_AutoExposureMaxBrightness=true;
	Lens.AutoExposureMinBrightness=Lens.AutoExposureMaxBrightness=0;
	Lens.bOverride_AutoExposureBias=true;
	Lens.AutoExposureBias=0;
	Lens.bOverride_VignetteIntensity=true;
	Lens.VignetteIntensity=.57f;
	Lens.bOverride_BloomIntensity=true;
	Lens.BloomIntensity=.42f;
	Lens.bOverride_SceneFringeIntensity=true;
	Lens.SceneFringeIntensity=1.25f;
	Lens.bOverride_MotionBlurAmount=true;
	Lens.MotionBlurAmount=.12f;
	Lens.bOverride_FilmGrainIntensity=true;
	Lens.FilmGrainIntensity=.45f;
}

void ACommuter::BeginPlay()
{
	Super::BeginPlay();
	if (APlayerController* Player=Cast<APlayerController>(Controller))
	{
		Player->SetInputMode(FInputModeGameOnly());
		Player->bShowMouseCursor=false;
		Player->PlayerCameraManager->ViewPitchMin=-78;
		Player->PlayerCameraManager->ViewPitchMax=82;
	}
}

void ACommuter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	APlayerController* Player=Cast<APlayerController>(Controller);
	ALastService* Trip=ServiceIn(GetWorld());
	if (!Player || !Player->PlayerInput || !Trip || Trip->ViewLocked()) return;
	const float Horizontal=Player->PlayerInput->GetRawKeyValue(EKeys::MouseX);
	const float Vertical=Player->PlayerInput->GetRawKeyValue(EKeys::MouseY);
	FRotator Rotation=Player->GetControlRotation();
	Rotation.Yaw+=Horizontal*.11f;
	Rotation.Pitch=FMath::Clamp(FRotator::NormalizeAxis(Rotation.Pitch)+Vertical*.11f,-78.f,82.f);
	Rotation.Roll=0;
	Player->SetControlRotation(Rotation);
	if (Trip->MotionLocked()) return;
	GetCharacterMovement()->MaxWalkSpeed=Trip->Crawling?107:Trip->Strikes==3 && !Trip->Bolted?390:Trip->Roof==ERoofState::Crossing?118:Player->IsInputKeyDown(EKeys::LeftShift)?355:213;
	AddMovementInput(GetActorForwardVector(),int(Player->IsInputKeyDown(EKeys::W))-int(Player->IsInputKeyDown(EKeys::S)));
	AddMovementInput(GetActorRightVector(),int(Player->IsInputKeyDown(EKeys::D))-int(Player->IsInputKeyDown(EKeys::A)));
	const float Walking=GetVelocity().Size2D();
	Stride+=Walking*DeltaSeconds*.041f;
	const float Bob=FMath::Min(1.f,Walking/200);
	const float Sway=Trip->Phase>=EJourney::Sealing ? Trip->Speed : 0;
	const float Lean=FMath::SmoothStep(25.f,76.f,float(-Rotation.Pitch));
	const float Step=FMath::Sin(Stride)*Bob;
	const float Eye=Trip->Crawling?10.f:Trip->Roof==ERoofState::Crossing?41.f:72.f;
	Camera->SetRelativeLocation(V(9+Lean*13,1.25*Step+2*Sway*FMath::Sin(Trip->Age*2.1),Eye+1.3*Bob*FMath::Sin(Stride*2)+.34*FMath::Sin(Trip->Age*1.7)+Sway*.55*FMath::Sin(Trip->Age*12)));
	for (int32 Index=0;Index<Legs.Num();Index++)
	{
		const float Swing=Index?Step:-Step;
		Legs[Index]->SetRelativeRotation(FRotator(Swing*19,0,0));
		Sleeves[Index]->SetRelativeRotation(FRotator(-Swing*(Index?5:11),0,0));
	}
	if (FMath::FloorToInt(Stride/UE_PI)!=LastStep && GetCharacterMovement()->IsMovingOnGround())
	{
		LastStep=FMath::FloorToInt(Stride/UE_PI);
		Trip->Sound(TEXT("Step"),Trip->Phase<EJourney::Sealing?.42f:.28f,FMath::FRandRange(.9f,1.12f));
	}
}

ALastService::ALastService()
{
	PrimaryActorTick.bCanEverTick=true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Track")));
	Platform=CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Station"));
	Platform->SetupAttachment(RootComponent);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Surface(TEXT("/Game/LastService/M_NightPrint"));
	Ink=Surface.Object;
	for (const TCHAR* Name : {TEXT("Room"),TEXT("Rail"),TEXT("Step"),TEXT("NorthBell"),TEXT("Slam"),TEXT("Hiss"),TEXT("Brake"),TEXT("Knock"),TEXT("Drone"),TEXT("Signal"),TEXT("Whisper"),TEXT("Skid"),TEXT("Latch"),TEXT("Gale"),TEXT("Turn"),TEXT("Tear"),TEXT("Horn"),TEXT("Impact")})
	{
		Sounds.Add(FName(Name),LoadObject<USoundWave>(nullptr,*FString::Printf(TEXT("/Game/LastService/S_%s.S_%s"),Name,Name)));
	}
}

void ALastService::BeginPlay()
{
	Super::BeginPlay();
	Drive=UMaterialInstanceDynamic::Create(Ink,this);
	Platform->SetMaterial(0,Drive);
	Station=Group();
	Platform->AttachToComponent(Station,FAttachmentTransformRules::KeepRelativeTransform);
	Block(Station,V(0,-560,-15),V(6800,766,30));
	Block(Station,V(0,-949,150),V(6800,20,330));
	Edge=Block(Station,V(0,-174,150),V(6800,12,330));
	for (int32 Side : {-1,1}) Block(Station,V(Side*3340,-550,150),V(24,800,330));
	for (int32 Bay=-8; Bay<=8; Bay++)
	{
		if (Bay%2==0) Block(Station,V(Bay*400,-703,160),V(76,76,320));
		else Block(Station,V(Bay*400,-855,50),V(232,60,100));
	}
	BuildExpress();
	BuildTrain();
	Train->SetRelativeLocation(V(0,0,-5000));
	Train->SetVisibility(false,true);
	Tunnel->SetVisibility(false,true);
	if (ACommuter* Person=Cast<ACommuter>(UGameplayStatics::GetPlayerCharacter(this,0))) BuildSuit(Person);
	Hum=UGameplayStatics::SpawnSound2D(this,Sounds.FindRef(TEXT("Room")),.55f);
	Enter(EJourney::Waiting);
}

void ALastService::Sound(const FName Name,float Gain,float Pitch)
{
	if (USoundBase* Clip=Sounds.FindRef(Name)) UGameplayStatics::PlaySound2D(this,Clip,Gain,Pitch);
}

void ALastService::Say(const FString& Text,float Seconds)
{
	Caption=Text;
	CaptionTime=Seconds;
}

void ALastService::Enter(EJourney Next)
{
	Phase=Next;
	Elapsed=0;
	UE_LOG(LogTemp,Display,TEXT("Last Service: stage %d at %.2fs"),int32(Phase),Age);
	switch (Phase)
	{
	case EJourney::Waiting: break;
	case EJourney::Passing:
		Express->SetVisibility(true,true);
		Wheels=UGameplayStatics::SpawnSound2D(this,Sounds.FindRef(TEXT("Rail")),.85f);
		break;
	case EJourney::Opening:
		Train->SetRelativeLocation(V(DoorX,0,0));
		Sound(TEXT("Knock"),.82f,.66f);
		Sound(TEXT("Hiss"));
		break;
	case EJourney::Boarding:
		Edge->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Say(TEXT("Last train to Port. It's a long walk home in this cold."));
		break;
	case EJourney::Sealing:
		Seal->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		Sound(TEXT("Slam"));
		break;
	case EJourney::Riding:
		RevealRoute();
		if (Hum) Hum->FadeOut(2,0);
		Hum=UGameplayStatics::SpawnSound2D(this,Sounds.FindRef(TEXT("Drone")),.24f);
		break;
	case EJourney::Braking:
		CaptionTime=0;
		Prompt.Reset();
		AtBrake=false;
		Alert->SetVisibility(false);
		SpeedDisplay->SetVisibility(false);
		StartView=GetWorld()->GetFirstPlayerController()->GetControlRotation();
		Sound(TEXT("Brake"));
		if (Hum) Hum->FadeOut(4,0);
		break;
	case EJourney::Credits:
		if (Wheels) Wheels->Stop();
		Sound(TEXT("Impact"));
		break;
	}
}

void ALastService::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	APlayerController* Player=GetWorld()->GetFirstPlayerController();
	if (!Player || !Player->GetPawn()) return;
#if WITH_EDITOR
	static const bool CheckRoute=FParse::Param(FCommandLine::Get(),TEXT("ServiceTest")) && !GIsEditor;
	if (CheckRoute) RunServiceCheck(*this,*Player);
#endif
	const V Position=Player->GetPawn()->GetActorLocation();
	const float Previous=Elapsed;
	Age+=DeltaSeconds;
	Elapsed+=DeltaSeconds;
	CaptionTime-=DeltaSeconds;
	Pulse=FMath::Max(0.f,Pulse-DeltaSeconds*1.6f);
	if (Phase==EJourney::Waiting)
	{
		if (Previous<6 && Elapsed>=6) Say(TEXT("Overtime at the plant again. Where's the rest of my shift?"),5);
		if (Previous<ArrivalDelay-6 && Elapsed>=ArrivalDelay-6)
		{
			Sound(TEXT("NorthBell"));
			Say(TEXT("Please stand behind the yellow line."));
		}
		if (Elapsed>=ArrivalDelay) Enter(EJourney::Passing);
	}
	if (Phase==EJourney::Passing)
	{
		if (Previous<18 && Elapsed>=18) Say(TEXT("It should have passed by now."));
		if (Previous<43 && Elapsed>=43) Say(TEXT("Every carriage is empty."));
		MoveExpress(Position.X);
	}
	const V Local=Position-V(DoorX,0,0);
	if (Phase==EJourney::Opening)
	{
		DoorGap=FMath::SmoothStep(.18f,BoardingDelay+.19f,Elapsed);
		if (DoorGap>=1) Enter(EJourney::Boarding);
	}
	if (Phase==EJourney::Boarding && Local.Y>-91) Enter(EJourney::Sealing);
	if (Phase==EJourney::Sealing)
	{
		DoorGap=1-FMath::SmoothStep(0.f,.21f,Elapsed);
		if (Elapsed>.52f) Enter(EJourney::Riding);
	}
	if (Phase>=EJourney::Opening)
	{
		for (int32 Side : {-1,1}) Leaves[CoachSlot*2+(Side+1)/2]->SetRelativeLocation(V(Side*(37+DoorGap*75),-169,0));
	}
	if (Phase==EJourney::Riding || Phase==EJourney::Braking)
	{
		UpdateRide(Local,DeltaSeconds);
		if (Phase==EJourney::Riding && AtBrake && Player->WasInputKeyJustPressed(EKeys::E)) Enter(EJourney::Braking);
	}
	else if (Phase==EJourney::Credits && Elapsed>6 && Player->WasInputKeyJustPressed(EKeys::R))
		UGameplayStatics::OpenLevel(this,FName(*UGameplayStatics::GetCurrentLevelName(this)));
}

bool ALastService::ViewLocked() const
{
	return Phase>=EJourney::Braking || Keypad || Retry>0 || (Seated() && Elapsed>=1.3f) || Roof==ERoofState::Ascending || Roof==ERoofState::Descending || (Bolted && LockTime<LockDuration);
}

bool ALastService::MotionLocked() const
{
	return ViewLocked() || Seated() || Climbing() || Roof==ERoofState::Perched;
}

void ALastService::Posture(ACharacter& Person,float Height)
{
	UCapsuleComponent* Capsule=Person.GetCapsuleComponent();
	const float Change=Height-Capsule->GetUnscaledCapsuleHalfHeight();
	Capsule->SetCapsuleHalfHeight(Height);
	Person.AddActorWorldOffset(V(0,0,Change),false,nullptr,ETeleportType::TeleportPhysics);
	CastChecked<ACommuter>(&Person)->ShowSuit(Height==88);
}

void ACommuter::ShowSuit(bool Visible)
{
	TInlineComponentArray<UProceduralMeshComponent*> Pieces(this);
	for (auto* Piece:Pieces) Piece->SetVisibility(Visible);
}

void ALastService::UpdateMap(ACharacter& Person,float DeltaSeconds)
{
	const float T=Elapsed;
	auto Crossed=[&](float Start){return T>=Start && T-DeltaSeconds<Start;};
	APlayerController* Player=GetWorld()->GetFirstPlayerController();
	Blink=1-FMath::SmoothStep(.2f,.62f,FMath::Abs(T-1.45f));
	if (T<1.3f) return;
	ACommuter& Rider=*CastChecked<ACommuter>(&Person);
	if (Crossed(1.3f))
	{
		Person.GetCharacterMovement()->DisableMovement();
		Sound(TEXT("Step"));
	}

	// Look up from the third aisle seat. Keep the screen centred through the lens move.
	const float Zoom=FMath::SmoothStep(2.6f,5.4f,T)-FMath::SmoothStep(18.55f,20.1f,T);
	const float Rise=FMath::SmoothStep(20.12f,20.93f,T);
	const float Stand=FMath::SmoothStep(20.34f,21.33f,T);
	const V Seat(MapSeat,MapSeatY*(1-Stand),90.15);
	const float Eye=34+38*Rise;
	const FRotator Focus=(V(MapX,0,MapZ)-Seat-V(0,0,Eye)).Rotation();
	const FRotator View=FMath::Lerp(FRotator(3,0,0),Focus,FMath::SmoothStep(2.f,3.6f,T));
	Person.SetActorLocation(Seat+V(DoorX,0,0),false,nullptr,ETeleportType::TeleportPhysics);
	Rider.Camera->SetRelativeLocation(V(9+6*(1-Rise),0,Eye));
	Rider.Camera->SetFieldOfView(FMath::Lerp(NormalFOV,23.5f,Zoom));
	Player->SetControlRotation(FMath::Lerp(View,FRotator::ZeroRotator,Stand));
	if (Crossed(20.12f)) Sound(TEXT("Step"),.54f,.88f);
	if (Crossed(21.33f)) Person.GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	if (Crossed(3.1f)) Say(TEXT("Sosny. Four stops and I'm home."),3.6f);
	if (Crossed(7.6f)) Say(TEXT("We didn't stop at Zavod."),2.4f);
	if (Crossed(10.36f)) Say(TEXT("Wait. WAIT! That's my stop!"),2.6f);
	if (Crossed(13.05f)) Say(TEXT("That was Port. There's only sea past Port."),2.6f);
	if (Crossed(15.75f)) Say(TEXT("I've got to find the conductor."),2.8f);
	constexpr float Times[]={4.9f,7.25f,8.7f,9.67f,10.36f,10.93f,11.34f,11.66f};
	float Progress=0;
	for (int32 I=1; I<UE_ARRAY_COUNT(Times); I++)
	{
		Progress+=FMath::Clamp((T-Times[I-1])/(Times[I]-Times[I-1]),0.f,1.f);
		if (Crossed(Times[I])) Sound(TEXT("Signal"),.62f,.82f+I*.1f);
	}
	// The final dot flashes past the last station but stays inside the physical bezel.
	const float Pixel=FMath::Min(41+Progress*68,497.f);
	Marker->SetRelativeLocation(V(MapX-1,(Pixel-256)*MapWidth/512,MapZ));
	if (Crossed(11.66f)) { Pulse=1; Sound(TEXT("Whisper")); }
	if (T>11.66f) Marker->SetVisibility(T<20.f && FMath::Fmod(T-11.66f,.61f)<.44f);
}
