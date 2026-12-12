#include "LastService.h"
#include "CarriageMesh.h"
#include "Camera/PlayerCameraManager.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Widgets/SViewport.h"

using namespace Service;

namespace
{

	constexpr int32 VentOffsets[]={480,1160};
	constexpr float LoosePitch=6.f;
	const double LooseHeight=244-49*FMath::Sin(FMath::DegreesToRadians(LoosePitch));

	void FallPanel(ALastService& Trip,UProceduralMeshComponent& Part,bool IsHatch,float& Time,float DeltaSeconds)
	{
		const float Hit=IsHatch?.5f:.64f;
		const float Previous=Time;
		Time+=DeltaSeconds;
		auto Crossed=[&](float At){ return Previous<At && Time>=At; };
		if (Crossed(Hit)) Trip.Sound(TEXT("Slam"),IsHatch?1.f:.82f,IsHatch?.73f:1.26f);
		if (Crossed(Hit+.18f)) Trip.Sound(TEXT("Latch"),.76f,IsHatch?.85f:1.4f);
		if (Crossed(Hit+.32f)) Trip.Sound(TEXT("Knock"),.4f,1.36f);

		const float Fall=FMath::Min(Time/Hit,1.f);
		const float Bounce=FMath::Clamp((Time-Hit)/.18f,0.f,1.f);
		const float Settle=FMath::Clamp((Time-Hit-.18f)/.14f,0.f,1.f);
		const float Pitch=(IsHatch?-5-313*Fall:LoosePitch-144*Fall*Fall)-51*Bounce+9*Settle;
		auto FloorAt=[&](float Degrees)
		{
			const float Angle=FMath::DegreesToRadians(Degrees);
			return (IsHatch?54:52)*FMath::Abs(FMath::Sin(Angle))+(IsHatch?3.5f:2.f)*FMath::Abs(FMath::Cos(Angle))+(IsHatch?1.5f:0.f);
		};
		const double Height=FMath::Lerp(IsHatch?294.:LooseHeight,double(FloorAt(42)),Fall)+490*Hit*Hit*Fall*(1-Fall);
		const float Lift=48*Bounce*(1-Bounce)+12*Settle*(1-Settle);
		const float Throw=IsHatch?FMath::Max(0.f,(Fall-.42f)/.58f):Fall*(2-Fall);
		const double Along=(IsHatch?ALastService::Hatch:ALastService::VentX)+(IsHatch?90:134)*Throw+25*Bounce+5*Settle;
		const double Yaw=(IsHatch?-9:11)*Throw;
		Part.SetRelativeLocationAndRotation(V(Along,0,(Fall<1?Height:FloorAt(Pitch))+Lift),FRotator(Pitch,Yaw,0));
		if (Time>=Hit+.32f) Time=-1;
	}

	void Brass(FCarriageMesh& Part)
	{
		Part.Fx=UV(2,1);
		Part.Rod(V(0,0,-16),V(0,0,16),2.5,0xe79b32);
		for (int32 End : {-1,1})
		{
			Part.Box(V(3,0,End*15),V(10,6,5),0xc07925);
			Part.Box(V(8,0,End*15),V(2,9,8),0x99652f);
		}
	}
}

void ALastService::BuildTasks()
{
	FCarriageMesh BrassPart;
	Brass(BrassPart);
	LooseHandle=Draw(Train,BrassPart,V(HandleSeat+5,128,60));
	LooseHandle->SetRelativeRotation(FRotator(90,12,0));
	FittedHandle=Draw(Gates[1],BrassPart,V(-15,-43,102));
	FCarriageMesh Details;
	FCarriageMesh Dot;
	Dot.Fx=UV(7,0);
	Dot.Quad(V(0,-.9,2.2),V(0,.9,2.2),V(0,2.2,.9),V(0,-2.2,.9),0xff3b0b);
	Dot.Quad(V(0,-2.2,.9),V(0,2.2,.9),V(0,2.2,-.9),V(0,-2.2,-.9),0xff3b0b);
	Dot.Quad(V(0,-2.2,-.9),V(0,2.2,-.9),V(0,.9,-2.2),V(0,-.9,-2.2),0xff3b0b);
	Marker=Draw(Train,Dot,V(MapX-1,(41-256)*MapWidth/512,MapZ));
	const int32 Span=Hatch-VentX;
	const int32 Mid=(Hatch+VentX)/2;
	Block(Train,V(Mid,0,RoofHeight-7),V(Span+380,316,14));
	Details.Box(V(Mid,0,RoofHeight-8),V(Span-112,312,16),0x626e77,Panel);
	for (int32 End : {-1,1})
	{
		const int32 X=Mid+End*Span/2;
		Details.Box(V(X+End*125,0,RoofHeight-8),V(138,312,16),0x626e77,Panel);
		Block(Train,V(X+End*175,0,395),V(18,315,192));
		Details.Box(V(X+End*175,0,351),V(15,300,108),Tar,Vent);
		for (int32 Side : {-1,1})
		{
			Details.Box(V(X,Side*104,RoofHeight-8),V(112,104,16),0x626e77,Panel);
			Details.Box(V(X+Side*58,0,273),V(5,109,50),Steel,Vent);
			Details.Box(V(X,Side*54,273),V(112,4,50),Steel,Panel);
			Details.Box(V(X,Side*60,300),V(124,12,4),Gold,Stripes);
			Details.Box(V(X+Side*61,0,300),V(11,110,4),Gold);
		}
	}
	FCarriageMesh Lid;
	Lid.Box(V(0,0,0),V(108,101,7),0x285849,Panel);
	Lid.Box(V(0,0,5),V(87,72,4),0x101b23);
	Lid.Rod(V(0,-18,11),V(0,18,11),4,Gold);
	Lid.Box(V(0,0,-4),V(36,12,1),Gold);
	RoofLid=Draw(Train,Lid,V(VentX,0,294));
	DropLid=Draw(Train,Lid,V(Hatch,0,294));
	for (int32 Side : {-1,1})
	{
		Details.Box(V(Mid,Side*145,312),V(Span+350,10,28),Steel,Panel);
		Details.Box(V(Mid,Side*145,369),V(Span+350,5,5),Gold);
		Block(Train,V(Mid,Side*146,386),V(Span+350,12,176));
		for (int32 I=0;I<16;I++)
		{
			int32 X=VentX-106+I*143;
			Details.Box(V(X,Side*145,347),V(5,5,48),Steel);
			Details.Box(V(X,Side*112,299),V(142,31,2),0x646b6d,Vent);
			Details.Fx=UV(7,0);
			Details.Box(V(X,Side*142,331),V(24,6,6),0xf49c21);
			Details.Fx=UV(0,0);
		}
	}
	FCarriageMesh Grill;
	Grill.Fx=UV(2,3);
	Grill.Tint=V(.61,.77,.94);
	Grill.Box(V(0,0,0),V(104,57,4),0x879293,Vent);
	VentCover=Draw(Train,Grill,V(VentX,0,LooseHeight));
	VentCover->SetRelativeRotation(FRotator(LoosePitch,0,0));
	for (int32 Side:{-1,1})
	{
		FCarriageMesh Screw;
		Screw.Rod(V(0,0,-6),V(0,0,0),1.35,Steel);
		Screw.Rod(V(0,0,-7),V(0,0,-5),3.5,0xc39356,12);
		Screw.Box(V(0,0,-7),V(1,6,1),Black);
		Fasteners.Add(Draw(Train,Screw,V(VentX+49,Side*22,245)));
		Details.Rod(V(VentX+49,Side*22,246),V(VentX+57,Side*22,248),2,Steel);
	}
	Details.Fx=UV(7,0);
	Details.Box(V(Hatch+84,0,310),V(12,97,15),0x39e8a4);
	Details.Sign(V(Hatch+166,0,361),125,58,0,ExitSign);
	Details.Fx=UV(0,0);
	for (int32 I=0;I<2;I++)
	{
		const int32 Side=I?1:-1, X=VentX+VentOffsets[I];
		const V Center(X,Side*60,354);
		Details.Box(Center,V(174,160,112),0x42605a,Panel);
		Details.Box(Center+V(-88,0,0),V(4,144,78),0x292c33,Vent);
		Details.Box(Center+V(-89,0,47),V(5,158,16),Gold,Stripes);
		Block(Train,Center,V(180,160,112));
	}
	Draw(Train,Details);
	FCarriageMesh Pad;
	Pad.Box(V(-1,0,0),V(2,19,28),Tar);
	Pad.Box(V(-2.6,0,0),V(2,18.4,27.4),0xb09565);
	Pad.Box(V(-3.6,0,0),V(.6,16.6,25.6),0x315346);
	Pad.Box(V(-3.9,0,9),V(.5,14.4,4.6),Black);
	for (int32 Side : {-1,1}) for (int32 End : {-1,1})
		Pad.Box(V(-3.95,Side*7.65,End*12),V(.2,.65,.65),Steel);
	constexpr uint8 Segments[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
	const V Strokes[]={V(0,0,1),V(0,.6,.5),V(0,.6,-.5),V(0,0,-1),V(0,-.6,-.5),V(0,-.6,.5),V::ZeroVector};
	for (int32 Index=0;Index<12;Index++)
	{
		const V Key(-4.45,(Index%3-1)*5,3.9-(Index/3)*4.35);
		Pad.Box(Key,V(1.2,4.6,3.9),Black);
		Pad.Box(Key+V(-.6,0,0),V(.6,4.2,3.5),Index==9?0xa04026:Index==11?0x286a6c:0x726653);
		const V Face=Key+V(-.92,0,0);
		if (Index==9 || Index==11)
		{
			const int32 Direction=Index==9?-1:1;
			Pad.Sign(Face,2,.32,0,Plain,White);
			for (int32 Side : {-1,1}) Pad.Box(Face+V(0,.65*Direction,.4*Side),V(.06,1.4,.3),White,Plain,FRotator(0,0,45*Side*Direction));
		}
		else for (int32 Bit=0;Bit<7;Bit++)
		{
			if (!(Segments[(Index+1)%11] & (1<<Bit))) continue;
			const bool Horizontal=Bit%3==0;
			Pad.Sign(Face+Strokes[Bit],Horizontal?1.4:.28,Horizontal?.28:1,0,Plain,White);
		}
	}
	Pad.Fx=UV(7,0);
	for (int32 Slot=0;Slot<4;Slot++) Pad.Sign(V(-4.2,(Slot-1.5)*3,8.5),1.65,.3,0,Plain,0xffb345);
	Pad.Box(V(-4.2,0,11.95),V(.3,6,.65),Red);
	auto* Housing=Draw(Gates[4],Pad,V(-4,-44.5,138));
	FCarriageMesh Light;
	Light.Fx=UV(7,0);
	Light.Box(V(0,0,0),V(.4,6.1,.75),0x29ff84);
	StatusLED=Draw(Housing,Light,V(-4.4,0,11.95));

	// A coat and a wig conceal the resin joints until the passenger is seen in profile.
	const V SeatCenter(5*Length+126,73,0);
	FCarriageMesh Doll,Wig;
	const uint32 Ivory=0xf9e3c6, Coat=0x557b76, Hair=0x271d20;
	Doll.Box(V(1,0,84),V(28,39,60),Coat,Fabric,FRotator(-5,0,0));
	Doll.Box(V(17,0,61),V(52,40,18),Coat,Fabric);
	Doll.Box(V(40,0,42),V(13,39,35),Coat,Fabric);
	for (int32 Side:{-1,1})
	{
		Doll.Rod(V(42,Side*10,7),V(40,Side*10,34),6,Ivory);
		Doll.Box(V(48,Side*10,5),V(23,14,9),Black);
		Doll.Rod(V(1,Side*23,110),V(9,Side*23,81),6,Coat);
		Doll.Rod(V(9,Side*23,81),V(33,Side*15,76),5,Ivory);
		Doll.Rod(V(9,Side*17,81),V(9,Side*29,81),3,Steel);
		Doll.Rod(V(30,Side*16,76),V(31,Side*16,76),5,Black);
		Doll.Box(V(36,Side*13,75),V(10,9,5),Ivory);
		Wig.Box(V(0,Side*12,123),V(22,6,47),Hair);
	}
	Doll.Rod(V(2,0,110),V(5,0,130),7,Ivory,14);
	Doll.Rod(V(4,0,119),V(4,0,120),7.4,Tar,14);
	Doll.Rod(V(6,0,124),V(4,0,145),11,Ivory,16);
	Doll.Rod(V(4,0,145),V(3,0,151),8,Ivory,16);
	Doll.Box(V(3,0,150),V(12,12,3),Ivory);
	Doll.Rod(V(2,0,151),V(2,0,152),4,Steel);
	Doll.Box(V(16,0,134),V(4,3,5),Ivory);
	Wig.Rod(V(4,0,134),V(3,0,153),14,Hair,16);
	Wig.Box(V(1,0,151),V(21,24,13),Hair);
	// The wool beret falls with the wig, leaving bare resin behind.
	Wig.Rod(V(2,0,148),V(-1,2,156),16,0x942236,16);
	Wig.Rod(V(-1,2,156),V(-3,2,161),14,0x77222b,16);
	Wig.Box(V(-3,2,160),V(20,20,3),0x77222b);
	Wig.Box(V(-3,2,162),V(4,4,3),0x942236);
	Doll.Box(V(0,0,113),V(32,43,7),0xc9ab84,Fabric);
	Doll.Box(V(17,-9,100),V(4,12,27),0xc9ab84,Fabric);
	Wig.Rod(V(3,0,153),V(1,0,157),10,Hair,14);
	for (int32 I=-5;I<=5;I++) Wig.Rod(V(-12,I*2.4,98+I%3*4),V(-6,I*2.4,149),2.3,Hair);
	Draw(Train,Doll,SeatCenter);
	DollHair=Draw(Train,Wig,SeatCenter);
}

bool ALastService::GateLocked(int32 Index) const
{
	return (Index==0 && Seated()) || (Index==1 && DoorHandle!=EHandleState::Fitted) || Index==3 ||
		(Index==4 && !Unlocked) || (Index==CarCount-1 && (Strikes<3 || Bolted));
}

void ALastService::UpdateClimb(ACharacter& Person,float DeltaSeconds)
{
	const float Prev=ClimbTime;
	ClimbTime+=DeltaSeconds;
	if (Roof==ERoofState::Stepping)
	{
		const float A=FMath::SmoothStep(0.f,.68f,ClimbTime);
		V Place=FMath::Lerp(ClimbFrom,V(DoorX+VentX,0,142.15),A);
		Place.Z+=17*FMath::Sin(UE_PI*A);
		Person.SetActorLocation(Place,false,nullptr,ETeleportType::TeleportPhysics);
		if (A>=1) { Roof=ERoofState::Perched; Sound(TEXT("Step")); }
		return;
	}
	const bool Up=Roof==ERoofState::Ascending;
	auto Ease=[&](float From,float To){ return FMath::SmoothStep(From,To,ClimbTime); };
	auto Crossed=[&](float At){ return Prev<At && ClimbTime>=At; };
	ACommuter& Rider=*CastChecked<ACommuter>(&Person);
	APlayerController* Player=GetWorld()->GetFirstPlayerController();
	V Destination=ClimbFrom;
	if (Up)
	{
		const FRotator Hinge(0,0,-101*Ease(.1f,.47f));
		RoofLid->SetRelativeLocationAndRotation(V(VentX,-50.5,294)+Hinge.RotateVector(V(0,50.5,0)),Hinge);
		const float Load=Ease(0,.22f);
		const float Jump=FMath::Clamp((ClimbTime-.22f)/.46f,0.f,1.f);
		const float Catch=Ease(.64f,.83f);
		const float Pull=Ease(.83f,1.38f);
		const float Over=Ease(.96f,1.46f);
		const float Land=Ease(1.34f,1.48f)-Ease(1.48f,1.77f);
		Destination.X+=86*Over;
		const double Hanging=ClimbFrom.Z-17*Load+119*Jump*(2-Jump)-9*Catch;
		Destination.Z=FMath::Lerp(Hanging,RoofHeight+57.15,Pull);
		Rider.Camera->SetRelativeLocation(V(9+10*(Pull-Over),-5*(Catch-Over),105-64*Pull-16*Land));
		const float Pitch=55-49*Ease(.28f,.75f)-15*Pull-7*Land;
		Player->SetControlRotation(FMath::Lerp(StartView,FRotator(Pitch,0,4*(Catch-Over)-2*Land),Ease(0,.43f)));
		if (Crossed(.22f)) Sound(TEXT("Step"),.93f,.78f);
		if (Crossed(.63f)) Sound(TEXT("Latch"),.66f,.69f);
		if (Crossed(1.38f)) Sound(TEXT("Step"),1.f,.65f);
	}
	else
	{
		const float Align=Ease(0,.46f);
		const float Drop=FMath::Square(FMath::Clamp((ClimbTime-.46f)/.74f,0.f,1.f));
		const float Land=Ease(1.2f,1.33f)-Ease(1.33f,1.67f);
		Destination=FMath::Lerp(ClimbFrom,V(DoorX+Hatch,0,ClimbFrom.Z),Align);
		Destination.Z=FMath::Lerp(ClimbFrom.Z,57.15,Drop);
		Rider.Camera->SetRelativeLocation(V(9,0,41-18*Align+82*Drop-21*Land));
		Player->SetControlRotation(FMath::Lerp(StartView,FRotator(-66+58*Ease(.55f,1.22f)-9*Land,0,3*Land),Align));
		if (Crossed(.46f)) Sound(TEXT("Latch"),.43f,.8f);
		if (Crossed(1.2f)) Sound(TEXT("Step"),1.f,.63f);
	}
	Person.SetActorLocation(Destination,false,nullptr,ETeleportType::TeleportPhysics);
	if (ClimbTime<(Up?1.77f:1.67f)) return;
	Roof=Up?ERoofState::Crossing:ERoofState::Beyond;
	if (!Up) Posture(Person,88);
	Rider.Camera->SetRelativeLocation(V(9,0,Up?41:72));
	Person.GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	if (Up) Say(TEXT("Keep low. Keep low."),2.4f);
	else
	{
		if (IsValid(Wind)) Wind->FadeOut(.65f,0);
		Sound(TEXT("NorthBell"),.6f,.65f);
		Say(TEXT("Severnaya? I never got off the train."));
	}
}

void ALastService::SetKeypad(APlayerController& Player,bool Open)
{
	Keypad=Open;
	Player.SetShowMouseCursor(Open);
	if (Open)
	{
		Digits.Reset();
		Denied=0;
		KeyCursor=4;
		LastKeypadPointer=FVector2D::ZeroVector;
		FInputModeGameAndUI Mode;
		Mode.SetHideCursorDuringCapture(false).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		if (auto* Viewport=GetWorld()->GetGameViewport()) Mode.SetWidgetToFocus(Viewport->GetGameViewportWidget());
		Player.SetInputMode(Mode);
	}
	else Player.SetInputMode(FInputModeGameOnly());
}

void ALastService::UpdateKeypad(APlayerController& Player)
{
	auto Hit=[&](const FKey& Key){return Player.WasInputKeyJustPressed(Key);};
	FVector2D Pointer;
	bool HasPointer=Player.GetMousePosition(Pointer.X,Pointer.Y);
#if WITH_EDITOR
	if (TestKeypadPointer.IsSet()) { Pointer=TestKeypadPointer.GetValue(); HasPointer=true; }
#endif
	const bool Click=HasPointer && Hit(EKeys::LeftMouseButton);
	int32 Hover=INDEX_NONE;
	if (HasPointer && (Click || Pointer!=LastKeypadPointer))
	{
		LastKeypadPointer=Pointer;
		int32 Width,Height;
		Player.GetViewportSize(Width,Height);
		const FKeypadLayout Layout(Width,Height);
		if (Click && !Layout.Body().IsInsideOrOn(Pointer)) { SetKeypad(Player,false); return; }
		for (int32 Index=0;Index<12;Index++) if (Layout.Button(Index).IsInsideOrOn(Pointer)) { Hover=Index; break; }
		if (Hover!=INDEX_NONE) KeyCursor=Hover;
	}
	if (!Click && Denied<=0)
	{
		if (Hit(EKeys::Up)) KeyCursor=(KeyCursor+9)%12;
		if (Hit(EKeys::Down)) KeyCursor=(KeyCursor+3)%12;
		if (Hit(EKeys::Left)) KeyCursor=(KeyCursor+11)%12;
		if (Hit(EKeys::Right)) KeyCursor=(KeyCursor+1)%12;
	}
	const bool Select=(Click && Hover!=INDEX_NONE) || Hit(EKeys::E) || Hit(EKeys::Enter);
	if (Hit(EKeys::Tab) || (Select && KeyCursor==11)) { SetKeypad(Player,false); return; }
	if (Denied>0) return;
	if (Hit(EKeys::BackSpace) || (Select && KeyCursor==9))
	{
		if (!Digits.IsEmpty()) Digits.LeftChopInline(1);
		return;
	}
	static const FKey Row[]={EKeys::Zero,EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight,EKeys::Nine};
	static const FKey Pad[]={EKeys::NumPadZero,EKeys::NumPadOne,EKeys::NumPadTwo,EKeys::NumPadThree,EKeys::NumPadFour,EKeys::NumPadFive,EKeys::NumPadSix,EKeys::NumPadSeven,EKeys::NumPadEight,EKeys::NumPadNine};
	int32 Digit=Select?(KeyCursor+1)%11:-1;
	for (int32 I=0;I<10;I++) if (Hit(Row[I]) || Hit(Pad[I])) Digit=I;
	if (Digit<0) return;
	KeyCursor=Digit==0?10:Digit-1;
	Digits+=FString::FromInt(Digit);
	Sound(TEXT("Signal"),.5f,1.f+.04f*Digit);
	if (Digits.Len()!=4) return;
	for (int32 I=0;I<4;I++) if (Digits[I]-'0'!=Code[I])
	{
		Denied=.83f;
		Digits.Reset();
		Pulse=.9f;
		Sound(TEXT("Knock"),.62f,.58f);
		return;
	}
	Unlocked=true;
	SetKeypad(Player,false);
	StatusLED->SetVisibility(true);
	Sound(TEXT("Latch"));
}

void ALastService::UpdateTasks(const FVector& Local,float DeltaSeconds)
{
	Prompt.Reset();
	Denied=FMath::Max(0.f,Denied-DeltaSeconds);
	TurnTime=FMath::Max(0.f,TurnTime-DeltaSeconds);
	if (PanelTime>=0) FallPanel(*this,Kicks==2?*DropLid:*VentCover,Kicks==2,PanelTime,DeltaSeconds);
	APlayerController* Player=GetWorld()->GetFirstPlayerController();
	ACharacter* Person=Player->GetCharacter();
	if (!Person) return;
	// Include the frame crossing the end so a hitch cannot skip the return to walking.
	if (Elapsed-DeltaSeconds<RideIntro) { UpdateMap(*Person,DeltaSeconds); return; }
	if (Climbing()) { UpdateClimb(*Person,DeltaSeconds); return; }
	if (Keypad) { UpdateKeypad(*Player); return; }
	const bool Use=Player->WasInputKeyJustPressed(EKeys::E);
	const float X=Local.X;
	const V Look=Player->GetControlRotation().Vector();
	auto BeginMove=[&](ERoofState State)
	{
		Person->GetCharacterMovement()->StopMovementImmediately();
		Person->GetCharacterMovement()->DisableMovement();
		ACommuter& Rider=*CastChecked<ACommuter>(Person);
		if (State==ERoofState::Stepping)
		{
			Rider.ShowSuit(false);
			Rider.Camera->SetRelativeLocation(V(9,0,72));
		}
		if (State==ERoofState::Ascending)
		{
			Posture(*Person,55);
			Rider.Camera->SetRelativeLocation(V(9,0,105));
		}
		StartView=Player->GetControlRotation();
		ClimbFrom=Person->GetActorLocation();
		Roof=State;
		ClimbTime=0;
		Prompt.Reset();
		CaptionTime=0;
	};
	if (Roof==ERoofState::Inside && FMath::Abs(X-VentX)<108)
	{
		Prompt=TEXT("Step onto seat");
		if (Use) BeginMove(ERoofState::Stepping);
		return;
	}
	if (Roof==ERoofState::Perched)
	{
		if (TurnTime>0) return;
		if (Look.Z<.38)
		{
			Prompt=TEXT("Step down");
			if (Use)
			{
				Person->SetActorLocation(V(DoorX+VentX-82,0,90.15));
				CastChecked<ACommuter>(Person)->ShowSuit(true);
				Person->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
				Roof=ERoofState::Inside;
			}
			return;
		}
		if (Screws<2)
		{
			Prompt=Screws?TEXT("Unscrew last fastener"):TEXT("Twist loose vent screw");
			if (Use)
			{
				int32 Side=Look.Y<0?0:1;
				if (!Fasteners[Side]->IsVisible()) Side=1-Side;
				Fasteners[Side]->SetVisibility(false);
				Screws++;
				if (Screws==2) PanelTime=0;
				TurnTime=.68f;
				Sound(TEXT("Turn"));
			}
		}
		else
		{
			Prompt=TEXT("Vault through vent");
			if (Use)
			{
				BeginMove(ERoofState::Ascending);
				Sound(TEXT("Latch"));
				Wind=UGameplayStatics::SpawnSound2D(this,Sounds.FindRef(TEXT("Gale")),.1f);
				if (Wind) Wind->AdjustVolume(1.4f,.95f);
			}
		}
		return;
	}
	if (Roof==ERoofState::Crossing)
	{
		if (FMath::Abs(X-Hatch)>110 || TurnTime>0 || Look.Z>-.16) return;
		Prompt=Kicks==2?TEXT("Climb down"):Kicks==1?TEXT("Kick again"):TEXT("Kick jammed hatch");
		if (Use)
		{
			if (Kicks==2) BeginMove(ERoofState::Descending);
			else
			{
				Kicks++;
				TurnTime=.58f;
				Sound(TEXT("Slam"),.92f,Kicks==1?.7f:1.2f);
				if (Kicks==1) DropLid->SetRelativeRotation(FRotator(-5,0,0));
				else PanelTime=0;
			}
		}
		return;
	}
	if (X<-632)
	{
		Prompt=TEXT("Try rear door");
		if (!TriedRear || Use)
		{
			TriedRear=true;
			Sound(TEXT("Latch"),.78f,.72f);
			Say(TEXT("Weird. It won't open. I could see more cars behind this one."));
		}
	}
	if (Car==1 && DoorHandle!=EHandleState::Fitted)
	{
		if (X>Length+618)
		{
			if (DoorHandle==EHandleState::Carried)
			{
				Prompt=TEXT("Fit brass handle");
				if (Use)
				{
					DoorHandle=EHandleState::Fitted;
					FittedHandle->SetVisibility(true);
					Sound(TEXT("Latch"));
					Say(TEXT("The tag on it had my name. In my handwriting."));
				}
			}
			else
			{
				Prompt=TEXT("Inspect empty socket");
				if (!TriedGate || Use)
				{
					TriedGate=true;
					Sound(TEXT("Knock"));
					Say(TEXT("The handle's been pulled off. Where did it go?"));
				}
			}
		}
		else if (DoorHandle==EHandleState::Missing)
		{
			const V ToBrass=LooseHandle->GetComponentLocation()-Player->PlayerCameraManager->GetCameraLocation();
			if (X>HandleSeat-15 && X<HandleSeat+111 && ToBrass.SizeSquared()<205*205 && V::DotProduct(Look,ToBrass.GetSafeNormal())>.964)
			{
				Prompt=TEXT("Pick up brass handle");
				if (Use)
				{
					DoorHandle=EHandleState::Carried;
					LooseHandle->SetVisibility(false);
					Sound(TEXT("Latch"));
					Say(TEXT("A door handle. It's still warm."));
				}
			}
		}
	}
	if (Car==3 && X>Length*3+478 && (!SawWall || Use))
	{
		SawWall=true;
		Sound(TEXT("Knock"),.7f,.54f);
		Say(TEXT("The door's gone. I can feel a draught behind me."),5);
	}
	if (Car==4 && X>Length*4+625 && !Unlocked)
	{
		Prompt=TEXT("Use keypad");
		if (Use)
		{
			SetKeypad(*Player,true);
			Person->GetCharacterMovement()->StopMovementImmediately();
		}
	}
	if (X>5*Length+6 && !MannequinSeen)
	{
		MannequinSeen=true;
		Sound(TEXT("Step"),.85f,.7f);
	}
	if (MannequinSeen && HairTime<1.25f)
	{
		HairTime+=DeltaSeconds;
		const float A=FMath::SmoothStep(0.f,.85f,HairTime);
		DollHair->SetRelativeLocation(V(5*Length+126+30*A,73-36*A,-96*A*A));
		DollHair->SetRelativeRotation(FRotator(0,34*A,0));
		if (HairTime>=1.25f) Say(TEXT("A wig. It's a shop mannequin."),3);
	}
}
