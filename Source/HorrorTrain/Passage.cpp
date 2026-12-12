#include "LastService.h"
#include "CarriageMesh.h"
#include "Camera/PlayerCameraManager.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

using namespace Service;

namespace
{

	constexpr int32 VentOffsets[]={480,1160};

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
	Lid.Box(V(0,0,0),V(111,104,7),0x325a5b,Panel);
	Lid.Box(V(0,0,5),V(87,72,4),0x101b23);
	Lid.Rod(V(0,-18,11),V(0,18,11),4,Gold);
	Lid.Box(V(0,0,-5),V(36,12,6),Gold);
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
	Grill.Box(V(0,0,0),V(109,102,4),0x748088,Panel);
	Grill.Box(V(0,0,-2),V(93,88,2),Tar);
	for (int32 I=-6;I<=6;I++) Grill.Box(V(I*7,0,-4),V(4,84,2),Steel,Plain,FRotator(16,0,0));
	VentCover=Draw(Train,Grill,V(VentX,0,247));
	for (int32 Side:{-1,1})
	{
		FCarriageMesh Screw;
		Screw.Rod(V(0,0,-6),V(0,0,0),1.35,Steel);
		Screw.Rod(V(0,0,-7),V(0,0,-5),3.5,0xc39356,12);
		Screw.Box(V(0,0,-7),V(1,6,1),Black);
		Fasteners.Add(Draw(Train,Screw,V(VentX+49,Side*28,245)));
		Details.Rod(V(VentX-52,Side*42,242),V(VentX-52,Side*42,247),2,Tar);
	}
	Details.Fx=UV(7,0);
	Details.Box(V(Hatch+84,0,310),V(12,97,15),0x39e8a4);
	Details.Sign(V(Hatch+166,0,361),125,58,0,ExitSign);
	Details.Fx=UV(0,0);
	for (int32 I=0;I<2;I++)
	{
		const int32 Side=I?1:-1, X=VentX+VentOffsets[I];
		const V Center(X,Side*60,354);
		Details.Box(Center,V(174,160,112),0x49545a,Panel);
		Details.Box(Center+V(-88,0,0),V(4,144,78),0x292c33,Vent);
		Details.Box(Center+V(-89,0,47),V(5,158,16),Gold,Stripes);
		Block(Train,Center,V(180,160,112));
	}
	Draw(Train,Details);
	FCarriageMesh Pad;
	Pad.Box(V(0,0,0),V(8,34,52),Steel,Panel);
	Pad.Sign(V(-4.2,0,0),31,48,0,KeysPanel);
	Pad.Fx=UV(7,0);
	Pad.Box(V(-4.4,0,25),V(1,23,2),Red);
	Draw(Gates[4],Pad,V(-14,0,135));
	FCarriageMesh Light;
	Light.Fx=UV(7,0);
	Light.Box(V(0,0,0),V(1,24,2),0x29ff84);
	StatusLED=Draw(Gates[4],Light,V(-19,0,160));

	// A coat and a wig conceal the resin joints until the passenger is seen in profile.
	const V SeatCenter(5*Length+126,73,0);
	FCarriageMesh Doll,Wig;
	const uint32 Ivory=0xf9e3c6, Coat=0x9c5754, Hair=0x271d20;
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
	const float Z=FMath::SmoothStep(.32f,1.86f,ClimbTime);
	const float Slide=Up?FMath::SmoothStep(0.f,.36f,ClimbTime):1.f;
	const int32 X=Up?VentX:Hatch;
	(Up?RoofLid:DropLid)->SetRelativeLocation(V(X,-110*Slide,294));
	V Destination=FMath::Lerp(ClimbFrom,V(DoorX+X,0,ClimbFrom.Z),FMath::SmoothStep(0.f,.4f,ClimbTime));
	Destination.Z=FMath::Lerp(ClimbFrom.Z,Up?RoofHeight+90.15:57.15,Z);
	// Tuck under the passing bridges before the capsule changes at the lip.
	const float Eye=Up?FMath::Lerp(72.f,8.f,Z):FMath::Lerp(41.f,105.f,Z);
	CastChecked<ACommuter>(&Person)->Camera->SetRelativeLocation(V(9,0,Eye));
	Person.SetActorLocation(Destination,false,nullptr,ETeleportType::TeleportPhysics);
	if (Prev<.5f && ClimbTime>=.5f) Sound(TEXT("Latch"),.43f,.8f);
	if (ClimbTime<1.86f) return;
	Roof=Up?ERoofState::Crossing:ERoofState::Beyond;
	Posture(Person,Up?55:88);
	CastChecked<ACommuter>(&Person)->Camera->SetRelativeLocation(V(9,0,Up?41:72));
	Person.GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	Sound(TEXT("Step"),.8f,.74f);
	if (Up) Say(TEXT("Keep low. Keep low."),2.4f);
	else
	{
		if (IsValid(Wind)) Wind->FadeOut(.65f,0);
		Sound(TEXT("Bell"),.6f,.65f);
		Say(TEXT("Minase? I never got off the train."));
	}
}

void ALastService::UpdateKeypad(APlayerController& Player)
{
	auto Hit=[&](const FKey& Key){return Player.WasInputKeyJustPressed(Key);};
	if (Hit(EKeys::Tab)) { Keypad=false; return; }
	if (Denied>0) return;
	if (Hit(EKeys::Up)) KeyCursor=(KeyCursor+9)%12;
	if (Hit(EKeys::Down)) KeyCursor=(KeyCursor+3)%12;
	if (Hit(EKeys::Left)) KeyCursor=(KeyCursor+11)%12;
	if (Hit(EKeys::Right)) KeyCursor=(KeyCursor+1)%12;
	const bool Select=Hit(EKeys::E) || Hit(EKeys::Enter);
	if (Select && KeyCursor==11) { Keypad=false; return; }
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
	Keypad=false;
	StatusLED->SetVisibility(true);
	Sound(TEXT("Latch"));
}

void ALastService::UpdateTasks(const FVector& Local,float DeltaSeconds)
{
	Prompt.Reset();
	Denied=FMath::Max(0.f,Denied-DeltaSeconds);
	TurnTime=FMath::Max(0.f,TurnTime-DeltaSeconds);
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
		ClimbFrom=Person->GetActorLocation();
		Person->GetCharacterMovement()->StopMovementImmediately();
		Person->GetCharacterMovement()->DisableMovement();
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
		if (Screws==2) VentCover->SetRelativeLocation(V(VentX,-111*FMath::SmoothStep(0.f,.55f,.68f-TurnTime),247));
		if (TurnTime>0) return;
		if (Look.Z<.38)
		{
			Prompt=TEXT("Step down");
			if (Use)
			{
				Person->SetActorLocation(V(DoorX+VentX-82,0,90.15));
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
		if (Kicks==2) DropLid->SetRelativeLocation(V(Hatch,-110*FMath::SmoothStep(0.f,.42f,.58f-TurnTime),294));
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
				DropLid->SetRelativeRotation(FRotator(Kicks==1?5:0,0,0));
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
			Keypad=true;
			Digits.Reset();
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
