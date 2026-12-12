#include "LastService.h"
#include "CarriageMesh.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

using namespace Service;

void ALastService::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	BuildStation();
}

void ALastService::BuildStation()
{
	FCarriageMesh Mesh;
	Mesh.Fx = UV(1,0);
	for (int32 Bay=-8; Bay<=8; ++Bay)
	{
		const double X = 400.*Bay;
		for (int32 Side : {-1,1})
		{
			const double WallY = Side<0 ? -940 : 270;
			Mesh.Sign(V(X,WallY,141),400,438,Side*90,Tile,0xd5dfdf,.58f);
			Mesh.Box(V(X,WallY-Side*2,118),V(400,3,13),0x167c89);
			Mesh.Box(V(X,WallY-Side*2,106),V(400,3,2),0x1a3849);
			Mesh.Box(V(X,WallY-Side*2,11),V(400,4,22),0x626f72);
			if (Bay%3==0)
			{
				Mesh.Box(V(X,WallY-Side*5,186),V(262,7,97),0x323f46);
				Mesh.Sign(V(X,WallY-Side*9,186),254,90,Side*90,Side>0?StationName:StationReverse);
			}
			else if (Side<0)
			{
				Mesh.Box(V(X,WallY+6,151),V(134,8,168),Steel);
				Mesh.Sign(V(X,WallY+11,151),129,163,-90,Bay%2 ? Advert : Poster);
			}
			else
			{
				for (int32 Cable=0; Cable<4; Cable++)
					Mesh.Box(V(X,258,40+Cable*6),V(400,5,4),Tar);
				Mesh.Box(V(X,257,189),V(8,9,341),Steel);
			}
		}
		for (int32 Strip=0; Strip<4; Strip++)
		{
			const double Y=-845+Strip*190;
			Mesh.Box(V(X,Y,-9),V(190,400,18),0xc0cbca,Stone,FRotator(0,90,0));
			Mesh.Box(V(X,Y,357),V(400,190,9),0xb3c2bd,Panel);
		}
		Mesh.Box(V(X,-250,.6),V(42,400,1),0xffca48,Tactile,FRotator(0,90,0));
		Mesh.Box(V(X,-196,1),V(27,400,2),0xfbf3d2,Stripes,FRotator(0,90,0));
		Mesh.Box(V(X,-168,-49),V(400,25,98),0x565d62,Panel);
		Mesh.Box(V(X,40,-104),V(400,470,10),0x373a40,Stone);
		Mesh.Box(V(X,45,361),V(400,450,15),0x576065,Vent);
		for (int32 Tie=0; Tie<6; ++Tie) Mesh.Box(V(X-183+Tie*67,0,-88),V(20,225,18),0x555452);
		for (int32 Side : {-1,1}) Mesh.Box(V(X,Side*75,-73),V(400,12,14),Steel);
		for (int32 Row : {-815,-460,-105,194})
		{
			Mesh.Box(V(X,Row,344),V(399,49,15),0x626f77,Vent);
			Mesh.Fx = UV(7,0);
			for (int32 Offset : {-9,9}) Mesh.Box(V(X,Row+Offset,335),V(369,13,5),0xecfff9);
			Mesh.Fx = UV(1,0);
		}
		Mesh.Box(V(X,-320,350),V(397,33,12),Tar,Vent);
		if (Bay%2==0)
		{
			Mesh.Box(V(X,-703,176),V(72,72,352),0xf0f5eb,Tile);
			Mesh.Box(V(X,-703,16),V(76,76,32),0x6b7978);
			Mesh.Box(V(X,-703,133),V(74,74,19),0x117786);
			for (int32 Side : {-1,1}) Mesh.Sign(V(X,-703-Side*37,193),64,97,Side*90,PlatformNumber);
			Mesh.Sign(V(X-37,-703,187),62,87,0,Warning);
			Mesh.Sign(V(X+37,-703,187),62,87,180,Warning);
			for (int32 Hanger : {-105,105}) Mesh.Rod(V(X+Hanger,-276,279),V(X+Hanger,-276,353),2.5,Tar);
			Mesh.Box(V(X,-276,272),V(289,15,55),Tar);
			Mesh.Sign(V(X,-284,272),283,51,90,Overhead);
			Mesh.Sign(V(X,-268,272),283,51,-90,Board);
			Mesh.Box(V(X,-313,1),V(39,114,1),0xe8ebde,CabArrow,FRotator(0,90,0));
		}
		else
		{
			Mesh.Box(V(X,-855,46),V(232,55,9),0x436574,Fabric);
			Mesh.Box(V(X,-876,76),V(232,8,48),0x4b6d7b,Panel,FRotator(0,0,-9));
			for (int32 Leg : {-90,90}) Mesh.Box(V(X+Leg,-850,21),V(7,41,42),Steel);
			for (int32 Arm=-2; Arm<=2; ++Arm) Mesh.Box(V(X+Arm*57,-850,56),V(4,49,15),Steel);
			Mesh.Box(V(X,-537,273),V(14,218,58),Tar);
			for (int32 Pole : {-80,80}) Mesh.Rod(V(X,-537+Pole,298),V(X,-537+Pole,354),2,Tar);
			Mesh.Sign(V(X-8,-537,273),214,55,0,Board);
			Mesh.Sign(V(X+8,-537,273),214,55,180,Board);
		}
	}
	for (int32 Side : {-1,1})
	{
		Mesh.Box(V(Side*3370,-556,173),V(45,770,354),0xd1d8d1,Tile);
		Mesh.Box(V(Side*3346,-566,125),V(8,170,250),Steel,Panel);
		Mesh.Sign(V(Side*3340,-566,169),105,61,Side>0?0:180,Warning);
	}
	Mesh.Finish(Platform,Ink);
}

USceneComponent* ALastService::Group()
{
	USceneComponent* Node = NewObject<USceneComponent>(this);
	Node->SetupAttachment(RootComponent);
	Node->RegisterComponent();
	return Node;
}

UProceduralMeshComponent* ALastService::Draw(USceneComponent* Parent, FCarriageMesh& Mesh, FVector Position)
{
	UProceduralMeshComponent* Part = NewObject<UProceduralMeshComponent>(Parent->GetOwner());
	Part->SetupAttachment(Parent);
	Part->SetRelativeLocation(Position);
	Mesh.Finish(Part,Drive);
	Part->RegisterComponent();
	return Part;
}

UBoxComponent* ALastService::Block(USceneComponent* Parent, FVector Center, FVector Size)
{
	UBoxComponent* Box = NewObject<UBoxComponent>(this);
	Box->SetupAttachment(Parent);
	Box->InitBoxExtent(Size*.5);
	Box->SetRelativeLocation(Center);
	Box->SetCollisionProfileName(TEXT("BlockAll"));
	Box->SetHiddenInGame(true);
	Box->RegisterComponent();
	return Box;
}

void ALastService::BuildExpress()
{
	Express = Group();
	FCarriageMesh Nose;
	const auto Hull = [](double Along, double Angle)
	{
		const double Width=173*FMath::Sqrt(1.-Along*Along);
		const double Radius=166*(1.-.77*FMath::Pow(Along,1.35));
		return V(Along*1130, Width*FMath::Sin(Angle),-38+Radius*(1+FMath::Cos(Angle)));
	};
	for (int32 Slice=0;Slice<28;Slice++)
	{
		for (int32 Facet=-14; Facet<14; ++Facet)
		{
			const double Start=Slice/28., End=(Slice+1)/28.;
			const double Angle=Facet*UE_PI/14, Next=(Facet+1)*UE_PI/14;
			uint32 Paint=Facet==7 || Facet==-8 ? Blue : White;
			if (Slice>=3 && Slice<=10 && FMath::Abs(Facet+.5)<4.5) Paint=0x16313b;
			if (Slice>=16 && Slice<=19 && FMath::Abs(FMath::Abs(Facet+.5)-4)<1.1) Paint=Glow;
			Nose.Fx=UV(Paint==Glow ? 7 : 0,0);
			Nose.Quad(Hull(Start,Angle),Hull(End,Angle),Hull(End,Next),Hull(Start,Next),Paint,0,.91+.09*FMath::Cos(Angle));
		}
	}
	Front=Draw(Express,Nose);
}

void ALastService::MoveExpress(float PlayerX)
{
	const float Duration=FMath::Max(2.1f,PassingDuration);
	const float Cruise=FMath::Max(4300.f,10500.f/(Duration-SkidTime*.5f));
	const float BrakeStart=Duration-SkidTime;
	const float Alpha=FMath::Clamp((Elapsed-BrakeStart)/SkidTime,0.f,1.f);
	const float StopCenter=Cruise*(Duration-SkidTime*.5f)-4530-Length*.5f;
	float Head=Cruise*Elapsed-4530;
	if (Elapsed>=BrakeStart)
	{
		if (CoachSlot==INDEX_NONE)
		{
			DoorX=FMath::Clamp(PlayerX,-3220.f,3220.f);
			const int32 Coach=FMath::RoundToInt((StopCenter-DoorX)/Length);
			CoachSlot=Coach%FleetSize;
			StopOffset=DoorX-(StopCenter-Coach*Length);
			Sound(TEXT("Skid"));
		}
		const float Remaining=1-Alpha;
		Head=StopCenter+Length*.5f-Cruise*SkidTime*.5f*Remaining*Remaining
			+StopOffset*FMath::SmoothStep(0.f,1.f,Alpha);
		if (IsValid(Wheels))
		{
			// Let the scrape take over without bending the rolling sound down an octave.
			Wheels->SetPitchMultiplier(1.f);
			Wheels->SetVolumeMultiplier(.825f*Remaining*Remaining);
		}
	}
	Front->SetRelativeLocation(V(Head,0,0));
	for (int32 Index=0;Index<FleetSize;Index++)
	{
		float Center=Head-Length*.5f-Index*Length;
		const float Loop=Length*FleetSize;
		if (Center>7200) Center-=FMath::CeilToFloat((Center-7200)/Loop)*Loop;
		PassingCars[Index]->SetRelativeLocation(V(Center,0,0));
	}
	if (Elapsed>=Duration) Enter(EJourney::Opening);
}

void ALastService::RevealRoute()
{
	for (int32 Index=0; Index<FleetSize; Index++)
	{
		if (Index==CoachSlot) PreviewDoors[Index]->SetVisibility(false);
		else PassingCars[Index]->SetVisibility(false,true);
	}
	Train->SetVisibility(true,true);
	Ghost->SetVisibility(false);
	StatusLED->SetVisibility(false);
	Claw->SetVisibility(false);
	Headlights->SetVisibility(false);
	Alert->SetVisibility(false);
	for (auto* Lamp:Warnings) Lamp->SetVisibility(false);
	FittedHandle->SetVisibility(false);
}
