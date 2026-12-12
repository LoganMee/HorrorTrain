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
	constexpr uint32 Marble=0xf0f2ed, Concrete=0x989b98, Plinth=0x434848, Iron=0x25292b;
	FCarriageMesh Mesh;
	Mesh.Fx=UV(1,0);
	for (int32 Bay=-8; Bay<=8; ++Bay)
	{
		const double X=400.*Bay;
		// Shallow precast coffers, with continuous light troughs down the concourse.
		Mesh.Box(V(X,-335,376),V(400,1210,18),Concrete,Panel);
		Mesh.Box(V(X+200,-335,353),V(26,1210,30),Concrete);
		for (int32 Row : {-703,-188})
		{
			Mesh.Box(V(X,Row,339),V(400,94,58),Concrete,Panel);
			Mesh.Box(V(X,Row,311),V(400,92,4),0x626664);
		}
		for (int32 Row : {-819,-470,110})
		{
			const bool Dark=(Row==-470 && (Bay==-3 || Bay==4)) || (Row==110 && Bay%4==2);
			Mesh.Box(V(X,Row,334),V(399,42,12),0x4f5654);
			Mesh.Box(V(X,Row,328),V(396,34,4),Iron);
			for (int32 Half : {-1,1})
			{
				const bool On=!Dark && !(Bay==1 && Half==1 && Row==-819);
				if (On) Mesh.Fx=UV(7,0);
				Mesh.Box(V(X+Half*99,Row,325),V(188,18,3),On?0xc4e5de:0x535b56);
				Mesh.Fx=UV(1,0);
			}
		}
		for (int32 Side : {-1,1})
		{
			const double Y=Side<0?-940:270;
			for (int32 Strip=0; Strip<4; ++Strip)
			{
				const double Along=X-150+Strip*100;
				Mesh.Sign(V(Along,Y,182),100,370,Side*90,Tile,Marble,.61f);
				Mesh.Box(V(Along-50,Y-Side,182),V(1,2,370),0x797d79);
			}
			Mesh.Box(V(X,Y-Side*2,8),V(400,5,34),Plinth);
			Mesh.Box(V(X,Y-Side*3,313),V(400,7,109),Concrete,Panel);
			Mesh.Box(V(X,Y-Side*4,258),V(400,7,3),Iron);
			if (Bay%4==0)
			{
				Mesh.Box(V(X,Y-Side*3,178),V(279,6,73),Plinth);
				Mesh.Sign(V(X,Y-Side*7,178),277,71,Side*90,Side>0?StationName:StationReverse);
			}
			else if (Side>0 && Bay==-1)
			{
				Mesh.Box(V(X,Y-6,190),V(87,13,87),Iron);
				Mesh.Sign(V(X,Y-13,190),84,84,90,Gauge);
			}
			else if (Side<0 && FMath::Abs(Bay)==3)
			{
				Mesh.Box(V(X,Y+4,171),V(172,7,99),Plinth);
				Mesh.Sign(V(X,Y+8,171),168,95,-90,Advert,0xabb1ac);
			}
			if (Side>0)
			{
				Mesh.Box(V(X,270,-52),V(400,7,107),Plinth);
				for (int32 Z : {33,43,53}) Mesh.Box(V(X,260,Z),V(400,6,5),Iron);
				Mesh.Box(V(X,256,43),V(5,3,34),0x747970);
			}
		}
		for (int32 Strip=0; Strip<4; Strip++)
			Mesh.Box(V(X,-845+Strip*190,-9),V(190,400,18),0x888e8c,Stone,FRotator(0,90,0));
		Mesh.Box(V(X,-250,.2),V(400,14,.6),0xdcc16e);
		Mesh.Box(V(X,-197,0),V(400,34,1),Marble);
		Mesh.Box(V(X,-168,-49),V(400,25,98),Plinth,Panel);
		Mesh.Box(V(X,40,-104),V(400,470,10),0x373a40,Stone);
		for (int32 Tie=0; Tie<6; ++Tie) Mesh.Box(V(X-183+Tie*67,0,-88),V(20,225,18),0x555452);
		for (int32 Side : {-1,1})
		{
			Mesh.Box(V(X,Side*75,-73),V(400,12,14),0x704531);
			Mesh.Box(V(X,Side*75,-66),V(400,14,3),Steel);
		}
		if (Bay%2==0)
		{
			Mesh.Box(V(X,-703,15),V(76,76,30),Plinth);
			Mesh.Box(V(X,-703,140),V(74,74,220),Marble,Tile);
			for (int32 Z : {106,204}) Mesh.Box(V(X,-703,Z),V(74.3,74.3,1),0x929691);
			// Flared load-bearing heads cast long shadows over the back of the platform.
			for (int32 Side : {-1,1})
			{
				Mesh.Quad(V(X-85,-703+Side*47,310),V(X+85,-703+Side*47,310),
					V(X+37,-703+Side*37,250),V(X-37,-703+Side*37,250),Concrete,Tile);
				Mesh.Quad(V(X+Side*85,-750,310),V(X+Side*85,-656,310),
					V(X+Side*37,-666,250),V(X+Side*37,-740,250),Concrete,Tile,.69f);
				Mesh.Sign(V(X,-703-Side*38,159),41,58,Side*90,PlatformNumber);
			}
			if (Bay%4==0)
			{
				for (int32 Hanger : {-77,77}) Mesh.Rod(V(X+Hanger,-276,280),V(X+Hanger,-276,367),1.5,Iron);
				Mesh.Box(V(X,-276,261),V(214,10,45),Iron);
				Mesh.Sign(V(X,-282,261),211,42,90,Overhead);
				Mesh.Sign(V(X,-270,261),211,42,-90,Board);
			}
		}
		else
		{
			Mesh.Box(V(X,-855,41),V(232,56,12),Concrete,Tile);
			for (int32 Leg : {-90,90}) Mesh.Box(V(X+Leg,-855,18),V(14,46,36),Plinth);
			if (Bay==1 || Bay==-5 || Bay==7)
			{
				Mesh.Box(V(X,-537,266),V(14,200,60),Iron);
				for (int32 Pole : {-75,75}) Mesh.Rod(V(X,-537+Pole,295),V(X,-537+Pole,367),1.5,Iron);
				Mesh.Sign(V(X-8,-537,266),195,55,0,Board);
				Mesh.Sign(V(X+8,-537,266),195,55,180,Board);
			}
		}
	}
	for (int32 Side : {-1,1})
	{
		Mesh.Box(V(Side*3370,-556,184),V(45,770,376),Concrete,Panel);
		Mesh.Box(V(Side*3346,-566,130),V(9,186,260),Iron);
		Mesh.Box(V(Side*3344,-566,125),V(7,170,250),Plinth,Panel);
		Mesh.Sign(V(Side*3340,-566,169),57,39,Side>0?0:180,Warning);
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

// The face is at X=0, with the driver's compartment extending along +X.
void Service::MotorCab(FCarriageMesh& Mesh, bool Returning)
{
	const UV Body(Returning?8:2,0), Light(Returning?9:7,0);
	Mesh.Fx=Body;
	Mesh.Box(V(239,0,124),V(462,344,280),CoachGreen,Panel);
	Mesh.Box(V(234,0,272),V(465,340,19),CoachRoof,Panel);
	Mesh.Box(V(235,0,286),V(458,304,16),CoachRoof,Panel);
	Mesh.Box(V(233,0,-29),V(452,315,33),Tar,Vent);
	Mesh.Box(V(2,0,126),V(26,332,273),CoachGreen,Panel);
	Mesh.Box(V(-12,0,147),V(4,335,100),CoachCream);
	Mesh.Box(V(-17,0,76),V(14,331,21),CoachCream);
	Mesh.Box(V(-16,0,58),V(13,329,5),CoachRed);
	Mesh.Box(V(-19,0,15),V(21,334,22),CoachRed,Panel);
	Mesh.Box(V(-33,0,-10),V(62,46,26),Tar);
	Mesh.Box(V(-65,0,-10),V(9,61,33),Steel,Vent);
	Mesh.Box(V(-15,0,254),V(13,127,33),Tar);
	Mesh.Sign(V(-22,0,254),118,30,0,Returning?OncomingSign:FleetPlate);
	Mesh.Box(V(-16,0,131),V(16,95,48),CoachGreen);
	Mesh.Sign(V(-25,0,131),88,42,0,RailEmblem);
	for (int32 S : {-1,1})
	{
		Mesh.Box(V(239,S*173,76),V(462,3,21),CoachCream);
		Mesh.Box(V(239,S*173,58),V(462,3,5),CoachRed);
		for (int32 Z : {9,19,29,39,49,249,259})
			Mesh.Box(V(239,S*174,Z),V(462,4,4),0x386c59);
		Mesh.Box(V(94,S*172,197),V(137,7,87),Tar);
		Mesh.Box(V(94,S*174,197),V(126,5,78),0x344641,Glass);
		Mesh.Box(V(231,S*173,169),V(88,6,146),Steel,Panel);
		Mesh.Box(V(231,S*176,193),V(66,4,73),Black,Glass);
		Mesh.Box(V(367,S*173,174),V(137,5,124),0x5a7263,Vent);
		Mesh.Sign(V(372,S*177,75),72,32,S*90,TrainLogo);
		Mesh.Rod(V(104,S*74,-47),V(103,S*74,-30),23,Black);
		Mesh.Box(V(-16,S*73,216),V(13,140,68),Tar);
		Mesh.Box(V(-21,S*73,216),V(6,131,59),0x385255,Glass);
		Mesh.Rod(V(-26,S*37,186),V(-26,S*104,225),2,Tar);
		Mesh.Rod(V(-26,S*72,219),V(-26,S*129,231),2,Tar);
		Mesh.Box(V(-20,S*92,111),V(15,62,25),Tar,Vent);
		Mesh.Box(V(-29,S*108,5),V(17,56,22),Black,Panel);
		// Steel bezels around recessed circular lamps. Keep the fog centres in sync.
		const V Lamp(-36,S*108,182);
		Mesh.Rod(Lamp+V(25,0,0),Lamp,27,Tar,20);
		Mesh.Rod(Lamp+V(1,0,0),Lamp-V(3,0,0),26,Steel,20);
		for (int32 Segment=0;Segment<20;Segment++)
		{
			auto Rim=[&](double Radius,int32 I)
			{
				const double Angle=I*UE_TWO_PI/20;
				return Lamp+V(-3,Radius*FMath::Cos(Angle),Radius*FMath::Sin(Angle));
			};
			Mesh.Quad(Rim(26,Segment),Rim(26,Segment+1),Rim(21,Segment+1),Rim(21,Segment),Steel);
			Mesh.Fx=Light;
			Mesh.Quad(Rim(21,Segment),Rim(21,Segment+1),Rim(0,0),Rim(0,0),0xffedc2);
			Mesh.Fx=Body;
		}
	}
}

void ALastService::BuildExpress()
{
	Express=Group();
	FCarriageMesh Nose;
	MotorCab(Nose,false);
	Front=Draw(Express,Nose);
	Front->SetRelativeRotation(FRotator(0,180,0));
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
	Front->SetRelativeLocation(V(Head+MotorLength,0,0));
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
	for (int32 I=0;I<2;++I)
	{
		Cuffs[I]->SetVisibility(false);
		Grips[I]->SetVisibility(false);
	}
	Headlights->SetVisibility(false);
	Alert->SetVisibility(false);
	for (auto* Lamp:Warnings) Lamp->SetVisibility(false);
	FittedHandle->SetVisibility(false);
}
