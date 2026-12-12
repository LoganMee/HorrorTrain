#include "LastService.h"
#include "CarriageMesh.h"
#include "Components/AudioComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"

using namespace Service;

namespace
{
constexpr uint32 Lining=0xf1e2bf, Veneer=0xb77a49, Walnut=0x704026, AgedBrass=0xe3ae5f;
constexpr uint32 SeaEnamel=0x588379, DeepEnamel=0x345e55, PaleStone=0xf0f2ed, Plinth=0x434848;
constexpr uint32 Oxblood=0x963e38, WinterCoat=0x303235, ScarfWool=0x822e38, GloveLeather=0x392821, BagLeather=0x75472e;

void Seat(FCarriageMesh& Mesh, double X, double Y, int32 Facing, uint32 Color, bool Inverted)
{
	const int32 Flip=Inverted?-1:1;
	auto Part=[&](double Along,double Across,double Z,double Depth,double Width,double Height,uint32 Paint,int32 Pattern=Plain,double Tilt=0.)
	{
		Mesh.Box(V(X+Along*Facing,Y+Across,Inverted?247-Z:Z),V(Depth,Width,Height),Paint,Pattern,FRotator(Tilt*Facing*Flip,0,Inverted?180:0));
	};
	Part(-4,0,3,53,50,5,0x292e2b);
	Part(-5,0,21,23,27,36,DeepEnamel,Panel);
	Part(1,0,40,52,52,11,Walnut,Wall);
	Part(3,0,47,52,49,10,Color,Fabric);
	Part(29,0,50,1.4,48,1.4,0xc17a56);
	Part(-23,0,83,11,51,87,Veneer,Wall,7);
	Part(-16,0,84,11,47,73,Color,Fabric,7);
	Part(-27,0,123,13,52,7,Walnut,Wall,7);
	Part(-30,0,85,3,44,58,Walnut,Wall,7);
	Part(-32,0,85,2,41,55,Veneer,Wall,7);
	Part(-35,0,103,2,32,13,AgedBrass,Plain,7);
	Part(-36,0,103,1,30,11,White,Route,7);
	for (int32 Arm : {-1,1})
	{
		Part(-12,Arm*25,56,8,4,28,Steel);
		Part(2,Arm*25,68,41,5,5,Walnut,Wall);
		Part(21,Arm*25,68,3,5.5,5.5,AgedBrass);
	}
}

void Satchel(FCarriageMesh& Mesh, V Center, double Yaw)
{
	const FRotator Turn(0,Yaw,0);
	auto Part=[&](V Offset,V Size,uint32 Paint)
	{
		Mesh.Box(Center+Turn.RotateVector(Offset),Size,Paint,Plain,Turn);
	};
	Part(V::ZeroVector,V(43,10,30),BagLeather);
	Part(V(0,5,8),V(43,2,14),0x925936);
	Part(V(0,0,17),V(16,5,6),GloveLeather);
	for (int32 Latch : {-1,1})
	{
		Part(V(Latch*14,6,1),V(4,1,26),GloveLeather);
		Part(V(Latch*14,7,1),V(5,2,4),AgedBrass);
	}
}

void Silhouette(FCarriageMesh& Mesh, double X, double Y, double Height, bool Eyes)
{
	const double Shoulder=Height-35;
	Mesh.Box(V(X,Y,Shoulder*.68),V(23,40,Shoulder*.64),Eyes?0x11141b:WinterCoat,Fabric);
	for (int32 Side : {-1,1})
	{
		Mesh.Rod(V(X,Y+Side*9,1),V(X,Y+Side*10,Shoulder*.47),8,Black);
		Mesh.Rod(V(X,Y+Side*28,Shoulder*.27),V(X,Y+Side*20,Shoulder-6),6,Eyes?0x13151a:WinterCoat);
		Mesh.Rod(V(X,Y,Shoulder-4),V(X,Y+Side*21,Shoulder-9),9,0x15151d);
	}
	Mesh.Rod(V(X,Y,Shoulder-5),V(X,Y,Height-6),10,Black);
	Mesh.Box(V(X,Y,Height-13),V(23,21,22),0x090c12,Plain,FRotator(0,0,11));
	if (Eyes) Mesh.Sign(V(X-12,Y,Height-14),19,21,0,Face);
}

void CoachStripes(FCarriageMesh& Mesh, double Along, double Across, double Width)
{
	Mesh.Box(V(Along,Across,76),V(Width,3,21),CoachCream);
	Mesh.Box(V(Along,Across,58),V(Width,3,5),CoachRed);
}

void CoachSkin(FCarriageMesh& Mesh, double Along, int32 Side, double Width)
{
	CoachStripes(Mesh,Along,Side*173.5,Width);
	for (int32 Rib : {9,19,29,39,49,249,259})
		Mesh.Box(V(Along,Side*174,Rib),V(Width,4,4),0x386c59);
	Mesh.Box(V(Along,Side*173,264),V(Width,5,4),CoachRoof);
}

void SideDoors(FCarriageMesh& Door, int32 Side)
{
	Door.Box(V(0,0,112),V(74,9,225),CoachGreen,Panel);
	Door.Box(V(0,4.5,112),V(74,1,223),Lining,Panel);
	Door.Box(V(0,5,15),V(74,1,27),Steel,Panel);
	Door.Box(V(0,0,155),V(47,12,85),Tar);
	Door.Box(V(0,0,155),V(41,13,78),0x647b75,Glass);
	Door.Box(V(-Side*35,0,112),V(4,14,224),Tar);
	CoachStripes(Door,Side*2,-4,70);
	Door.Sign(V(0,5.5,87),48,20,-90,Warning);
}

void Partition(FCarriageMesh& Door, double X, int32 Facing, int32 Label, bool HasHandle)
{
	Door.Box(V(X,0,104),V(8,111,208),SeaEnamel,Panel);
	Door.Box(V(X,0,14),V(9,103,24),Steel,Panel);
	Door.Box(V(X,0,136),V(10,68,96),Tar);
	Door.Box(V(X,0,136),V(11,61,90),0x485d59,Glass);
	Door.Box(V(X,0,63),V(9,78,32),AgedBrass);
	Door.Sign(V(X-6*Facing,0,63),73,27,Facing>0?0:180,Label);
	Door.Box(V(X-5*Facing,-43*Facing,102),V(3,9,39),Tar);
	if (HasHandle)
	{
		for (int32 End : {-1,1}) Door.Box(V(X-9*Facing,-43*Facing,102+End*15),V(6,6,5),Walnut);
		Door.Rod(V(X-12*Facing,-43*Facing,86),V(X-12*Facing,-43*Facing,118),2.5,AgedBrass);
	}
}
}

void ALastService::BuildTrain()
{
	Train=Group();
	Tunnel=Group();
	Block(Train,V(Cab*.5-100,0,-10),V(Cab+1420,348,20));
	Block(Train,V(-794,0,120),V(15,350,250));
	Block(Train,V(Cab*.5-403,166,122),V(Cab+815,15,250));
	Block(Train,V(-435,-166,122),V(722,15,250));
	Block(Train,V(Cab*.5+300,-166,122),V(Cab+452,15,250));
	Seal=Block(Train,V(0,-166,120),V(150,15,245));
	Seal->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Block(Train,V(-4100,-174,125),V(6610,18,295));
	for (int32 Index=0; Index<CarCount; ++Index) BuildCar(Index);
	BuildTasks();
	FCarriageMesh Bore;
	Bore.Fx=UV(4,0);
	for (int32 Side : {-1,1})
	{
		Bore.Box(V(8000,Side*415,240),V(24000,12,900),0x131a26,Stone);
		for (int32 Wire=0;Wire<5;Wire++) Bore.Box(V(7400,Side*375,52+Wire*22),V(22100,9,3),0x2a3037);
		for (int32 Index=-3;Index<24;Index++)
		{
			const int32 X=Index*860+Side*158;
			Bore.Box(V(X,Side*340,130),V(24,12,512),0x333541);
			Bore.Box(V(X,Side*314,155),V(260,19,37),Tar);
			Bore.Fx=UV(5,0);
			Bore.Box(V(X,Side*300,155),V(242,10,16),Index%4?0xc9e6fc:0xff7133);
			Bore.Box(V(X,Side*350,447),V(215,12,12),Index%4?0x799295:0xe55421);
			Bore.Fx=UV(4,0);
			Bore.Box(V(X,Side*370,426),V(31,34,331),0x323c45);
			Bore.Box(V(X,Side*282,573),V(31,250,28),0x475060,Panel,FRotator(0,0,Side*32));
			Bore.Box(V(X,Side*103,635),V(31,208,28),0x394353);
		}
	}
	// Low service bridges repeat in phase with the moving tunnel.
	for (int32 X=-1720;X<20000;X+=3440)
	{
		Bore.Box(V(X,0,451),V(118,750,25),0x54606a,Panel);
		Bore.Box(V(X-60,0,448),V(4,364,18),Gold,Stripes);
		for (int32 Side:{-1,1})
		{
			Bore.Box(V(X,Side*238,504),V(32,21,108),Steel);
			Bore.Fx=UV(5,0);
			Bore.Box(V(X-63,Side*188,445),V(6,14,9),0xed6616);
			Bore.Fx=UV(4,0);
		}
	}
	Bore.Box(V(8000,0,660),V(24000,816,12),0x141824,Stone);
	// The track repeats on the same 3440 cm loop as the tunnel lights.
	Bore.Box(V(14500,0,-83),V(11200,816,15),0x202735,Stone);
	for (int32 X=8960; X<20000; X+=86)
		Bore.Box(V(X,0,-72),V(27,244,9),0x46505a,Panel);
	for (int32 Side:{-1,1})
	{
		Bore.Box(V(14500,Side*73,-61),V(11200,9,14),0x414854);
		Bore.Box(V(14500,Side*73,-53),V(11200,10,3),0xa2b1ba);
		Bore.Box(V(14500,Side*325,-59),V(11200,162,37),0x323c45);
	}
	Bore.Box(V(40000,0,220),V(12,13000,13000),Black);
	Draw(Tunnel,Bore);
	BuildCab();
	BuildFinale();
}

void ALastService::BuildCar(int32 Index)
{
	const int32 X=Index*Length;
	const V Colors[]={V(.91,.98,1),V(.86,.94,.93),V(.69,.83,.79),V(.61,.77,.94),V(.96,1,.92),V(.9,.86,.84),V(1,.86,.66),V(.76,.85,.96),V(1,.28,.19)};
	FCarriageMesh Mesh;
	Mesh.Tint=Colors[Index];
	Mesh.Fx=UV(2,Index);
	for (int32 Bay=-4;Bay<=4;++Bay)
	{
		const int32 Along=Bay*160;
		const bool Entry=Index==0 && Bay==0;
		Mesh.Box(V(Along,0,-5),V(160,345,10),Index==4?0xc7bda8:0x55564f,Index==4?Stone:Carpet);
		if (X+Along==VentX || X+Along==Hatch)
		{
			const bool CeilingVent=X+Along==VentX;
			const double HalfWidth=CeilingVent?28.5:53;
			for (int32 EdgeSide : {-1,1})
			{
				Mesh.Box(V(Along,EdgeSide*(167+HalfWidth)*.5,250),V(160,167-HalfWidth,8),Lining,Panel);
				Mesh.Box(V(Along+EdgeSide*68,0,250),V(24,2*HalfWidth,8),CeilingVent?Lining:Gold,CeilingVent?Panel:Stripes);
			}
		}
		else
		{
			Mesh.Box(V(Along,0,250),V(160,334,8),Lining,Panel);
			Mesh.Box(V(Along,0,244),V(104,57,4),0x879293,Vent);
		}
		for (int32 Side : {-1,1})
		{
			Mesh.Box(V(Along,Side*44,1),V(160,3,1),Index==4?Gold:AgedBrass);
			Mesh.Box(V(Along,Side*82,241),V(160,29,10),DeepEnamel);
			Mesh.Fx=UV(3,Index);
			Mesh.Box(V(Along,Side*82,235),V(153,23,3),0xfffae2);
			Mesh.Fx=UV(2,Index);
			Mesh.Box(V(Along,Side*130,222),V(160,77,8),Lining,Panel,FRotator(0,0,Side*26));
			if (Entry && Side==-1)
			{
				Mesh.Box(V(0,-167,244),V(160,14,42),CoachGreen);
				Mesh.Box(V(0,-165,274),V(160,14,20),CoachRoof);
				Mesh.Box(V(0,-151,282),V(160,28,28),CoachRoof,Plain,FRotator(0,0,-38));
				Mesh.Box(V(0,-176,245),V(160,4,18),Tar);
				Mesh.Fx=UV(7,0);
				Mesh.Box(V(0,-179,245),V(122,4,5),0xff9c28);
				Mesh.Fx=UV(2,Index);
				for (int32 Jamb : {-1,1})
				{
					Mesh.Box(V(Jamb*77,-167,111),V(6,15,222),Steel);
					Mesh.Rod(V(Jamb*84,-146,16),V(Jamb*84,-146,212),2,Steel);
					for (int32 Mount : {16,212}) Mesh.Box(V(Jamb*84,-152,Mount),V(5,15,5),AgedBrass);
				}
				continue;
			}
			Mesh.Box(V(Along,Side*166,45),V(160,13,90),CoachGreen,Panel);
			Mesh.Box(V(Along,Side*166,228),V(160,13,72),CoachGreen,Panel);
			Mesh.Box(V(Along,Side*165,274),V(160,14,20),CoachRoof);
			Mesh.Box(V(Along,Side*151,282),V(160,28,28),CoachRoof,Plain,FRotator(0,0,Side*38));
			CoachSkin(Mesh,Along,Side,160);
			Mesh.Box(V(Along,Side*159,45),V(160,2,90),Veneer,Wall);
			Mesh.Box(V(Along,Side*159,219),V(160,2,54),Lining,Panel);
			Mesh.Box(V(Along,Side*157,85),V(160,13,6),Walnut,Wall);
			Mesh.Box(V(Along,Side*157,9),V(160,3,16),DeepEnamel,Panel);
			Mesh.Box(V(Along,Side*165,169),V(103,17,3),Steel);
			for (int32 End : {-1,1})
			{
				Mesh.Box(V(Along+End*67,Side*166,141),V(26,14,104),CoachGreen);
				Mesh.Box(V(Along+End*67,Side*159,141),V(26,2,102),Lining);
				Mesh.Box(V(Along+End*53,Side*165,141),V(6,16,102),Tar);
				Mesh.Box(V(Along,Side*165,141+End*48),V(107,16,7),Tar);
				Mesh.Box(V(Along+End*48,Side*165,141+End*42),V(14,14,10),Tar,Plain,FRotator(38,0,0));
			}
			Mesh.Box(V(Along,Side*132,198),V(160,54,4),Steel,Vent);
			Mesh.Rod(V(Along-80,Side*103,199),V(Along+80,Side*103,199),2,Steel);
			Mesh.Rod(V(Along-74,Side*105,199),V(Along-74,Side*127,231),2,Steel);
			Mesh.Box(V(Along,Side*103,201),V(50,3,12),AgedBrass);
			Mesh.Sign(V(Along,Side*100.5,201),47,10,Side*90,Reserved);
			if (Index==6 || Index==8) Mesh.Sign(V(Along,Side*154,140),100,89,Side*90,Index==6?Eye:Stain,0xbda79b);
		}
	}
	for (int32 End : {-1,1})
	{
		Mesh.Box(V(End*760,0,-6),V(80,335,12),0x5a6067,Vent);
		// Keep the underside above the destination and call displays (top at 242 cm).
		Mesh.Box(V(End*760,0,248),V(80,348,10),Steel);
		for (int32 Side : {-1,1})
		{
			Mesh.Box(V(End*760,Side*166,122),V(80,14,284),CoachGreen,Panel);
			Mesh.Box(V(End*760,Side*166,275),V(80,14,22),CoachRoof);
			Mesh.Box(V(End*760,Side*159,121),V(80,2,242),Lining,Panel);
			CoachSkin(Mesh,End*760,Side,80);
		}
	}
	if (Index==0)
	{
		for (int32 Side : {-1,1})
		{
			Mesh.Box(V(-788,Side*111,115),V(20,114,230),Veneer,Wall);
			Mesh.Box(V(-775,Side*56,106),V(7,7,212),Tar);
			Mesh.Sign(V(-777,Side*108,147),78,46,180,Side>0?Route:Warning);
		}
		Mesh.Box(V(-788,0,228),V(20,336,42),Lining,Panel);
		Mesh.Sign(V(-776,0,226),137,26,180,Display);
		Partition(Mesh,-785,-1,Warning,true);
		Mesh.Box(V(0,0,-21),V(1598,343,27),0x343b36,Panel);
		Mesh.Box(V(0,0,273),V(1590,306,34),CoachRoof,Panel);
		Mesh.Box(V(160,-174,223),V(93,4,41),CoachCream);
		Mesh.Sign(V(160,-177,223),88,37,90,TrainLogo);
		Mesh.Box(V(0,162,141),V(156,10,103),Tar);
		Mesh.Sign(V(0,156,141),151,96,90,CabArrow);
		Mesh.Box(V(0,155,80),V(149,7,33),Tar);
		Mesh.Sign(V(0,150,80),142,29,90,Display);
	}
	for (int32 Side : {-1,1})
	{
		for (int32 Row=-5;Row<=5;Row++)
		{
			if (Index==0 && FMath::Abs(Row)<=1) continue;
			const double Along=Row*126;
			if ((Index==3 && Row>=-2 && Row<=0) || (Index==4 && Row==1) || (Index==5 && (Row==2 || Row==0 || Row==-1) && Side==1)) continue;
			if (Index==4)
			{
				Mesh.Box(V(Along,Side*111,123),V(43,43,246),PaleStone,Tile);
				Mesh.Box(V(Along,Side*111,12),V(45,45,24),Plinth);
				Mesh.Box(V(Along,Side*111,232),V(55,55,27),0x989b98,Panel);
				Mesh.Box(V(Along,Side*111,106),V(43.5,43.5,1),0x929691);
				int32 Digit=2;
				for (int32 I=0;I<4;I++) if (Row==CodeRows[I] && Side==(I%2?1:-1)) Digit=Code[I];
				Mesh.Sign(V(Along-22,Side*111,155),39,58,0,PillarDigits+Digit);
				Mesh.Sign(V(Along+22,Side*111,155),39,58,180,PillarDigits+Digit);
				Mesh.Sign(V(Along,Side*89,155),39,58,Side*90,PillarDigits+Digit);
				Mesh.Box(V(Along,Side*61,1),V(126,9,1),0xdcc16e);
				if (Row%2==0) Mesh.Sign(V(Along,Side*88,210),40,20,Side*90,StationName);
			}
			else if (Index==8)
			{
				Mesh.Box(V(Along,Side*146,35),V(118,34,70),Tar,Vent);
				for (int32 Wire=0;Wire<6;Wire++)
				{
					const double Drop=80+65*FMath::Sin(Row*3.58+Side*Wire*1.6);
					for (int32 Segment=0; Segment<8; ++Segment)
					{
						auto Knot=[&](double Alpha) { return V(Along-63+126*Alpha,Side*(109+Wire*7),235-Drop*.7*FMath::Sin(UE_PI*Alpha)); };
						Mesh.Rod(Knot(Segment/8.),Knot((Segment+1)/8.),2,Wire==3?White:Tar,5);
					}
				}
			}
			else
			{
				const int32 Facing=Index==6 || Index==7 || (Index==2 && Row>2) ? -1 : 1;
				for (int32 SeatIndex=0;SeatIndex<2;SeatIndex++) Seat(Mesh,Along,Side*(73+SeatIndex*54),Facing,Index==6?0xab3027:Oxblood,Index==3);
				if (Index==6 && (Row+Side)%3==0) Silhouette(Mesh,Along-9,Side*128,153,true);
				if (Index==7)
				{
					Silhouette(Mesh,Along-8,Side*77,156,false);
					Mesh.Box(V(Along-8,Side*77,121),V(27,35,10),ScarfWool,Fabric);
					Mesh.Box(V(Along-21,Side*73,101),V(4,11,38),ScarfWool,Fabric);
					Mesh.Sign(V(Along-24,Side*89,107),18,11,0,Id);
					Satchel(Mesh,V(Along-12,Side*129,67),90);
				}
			}
			if (Index==8) continue;
			Block(Train,V(X+Along,Side*(Index==4?116:103),Index==3?182:63),V(Index==4?45:83,Index==4?45:110,127));
		}
		Mesh.Box(V(782,Side*111,116),V(29,114,232),Veneer,Wall);
		Mesh.Box(V(782,Side*111,23),V(30,114,46),DeepEnamel,Panel);
		Mesh.Box(V(782,Side*111,47),V(31,114,3),AgedBrass);
		Mesh.Box(V(765,Side*56,106),V(7,7,212),Tar);
		Mesh.Box(V(764,Side*60,108),V(4,3,215),Steel);
		Mesh.Sign(V(766,Side*109,153),76,45,0,Side<0?CarSigns+Index:Route);
		Mesh.Sign(V(766,Side*109,86),49,60,0,Side<0?Warning:Index==5?Poster:Index>5?Eye:Advert);
		Block(Train,V(X+782,Side*111,117),V(28,114,235));
	}
	Mesh.Box(V(781,0,228),V(32,336,42),Lining,Panel);
	if (Index==0)
	{
		Mesh.Box(V(MapX+6,0,MapZ),V(10,128,36),AgedBrass,Panel);
		Mesh.Box(V(MapX+1,0,MapZ),V(1,121,33),Tar);
		Mesh.Fx=UV(0,0);
		Mesh.Sign(V(MapX,0,MapZ),MapWidth,31,0,TripMap);
		Mesh.Fx=UV(2,0);
	}
	else
	{
		Mesh.Box(V(763,0,227),V(6,149,30),Black);
		Mesh.Sign(V(759,0,227),143,26,0,Index==4?PlatformArrow:Index==CarCount-1?Brake:Display);
	}
	Mesh.Box(V(773,0,1),V(45,111,2),0x8d8b7d,Stripes);
	FCarriageMesh Door;
	Door.Tint=Colors[Index];
	Door.Fx=UV(2,Index);
	if (Index==3)
	{
		Door.Box(V(-21,0,121),V(24,331,242),PaleStone,Tile);
		Door.Box(V(-34,0,12),V(4,331,24),Plinth);
		Door.Sign(V(-37,0,174),129,36,0,StationName);
	}
	else if (Index==CarCount-1)
	{
		// A real opening in the sash lets the conductor remain visible during the slam.
		Door.Tint=V(1,.98,.94);
		Door.Fx=UV(0,0);
		Door.Box(V(0,0,43),V(8,111,86),SeaEnamel,Panel);
		Door.Box(V(0,0,199),V(8,111,18),SeaEnamel,Panel);
		for (int32 S:{-1,1})
		{
			Door.Box(V(0,45*S,138),V(8,21,104),SeaEnamel,Panel);
			Door.Box(V(0,35*S,138),V(10,4,104),Tar);
			Door.Box(V(0,0,138+S*52),V(10,73,5),Tar);
			Door.Box(V(18,-44,117+S*20),V(30,7,6),Steel);
		}
		Door.Box(V(0,54,104),V(10,3,208),Tar);
		Door.Sign(V(-5,0,58),70,26,0,ExitSign);
		Door.Box(V(-8,-44,117),V(8,7,44),Steel);
		Door.Rod(V(31,-44,96),V(31,-44,139),3,AgedBrass);
	}
	else Partition(Door,0,1,DoorMark,Index!=1);
	if (Index==0)
	{
		for (int32 Slot=0;Slot<FleetSize;Slot++)
		{
			auto* Coach=Draw(Express,Mesh);
			PassingCars.Add(Coach);
			PreviewDoors.Add(Draw(Coach,Door,V(782,0,0)));
			for (int32 Side : {-1,1})
			{
				FCarriageMesh Leaf;
				Leaf.Tint=Mesh.Tint;
				Leaf.Fx=UV(2,0);
				SideDoors(Leaf,Side);
				Leaves.Add(Draw(Coach,Leaf,V(Side*37,-169,0)));
			}
		}
		Express->SetVisibility(false,true);
	}
	else
	{
		if (Index==3)
		{
			Seat(Mesh,VentX-X,0,1,Oxblood,false);
			Block(Train,V(VentX,0,25),V(52,53,50));
		}
		Draw(Train,Mesh,V(X,0,0));
	}
	Gates.Add(Draw(Train,Door,V(X+782,0,0)));
	GateBlocks.Add(Block(Train,V(X+(Index==3?750:782),0,105),V(10,111,210)));
	if (Index==2)
	{
		FCarriageMesh Figure;
		Silhouette(Figure,0,0,186,true);
		Ghost=Draw(Train,Figure,V(X+35,0,0));
	}


}

void ALastService::BuildCab()
{
	FCarriageMesh Room,Instruments,Lamp;
	const V Origin(Cab,0,0);
	Room.Box(V(212,0,-6),V(474,346,12),0x494a43,Carpet);
	Room.Box(V(212,0,250),V(474,346,12),Lining,Panel);
	Room.Box(V(445,0,45),V(14,343,90),CoachGreen,Panel);
	Room.Box(V(445,0,243),V(18,345,14),Tar);
	Room.Box(V(422,0,237),V(37,316,5),DeepEnamel);
	for (int32 Side:{-1,1})
	{
		Room.Box(V(212,Side*167,121),V(474,10,250),Lining,Panel);
		Room.Box(V(212,Side*161,43),V(474,3,86),SeaEnamel,Panel);
		Room.Box(V(212,Side*159,87),V(474,5,5),Walnut,Wall);
		Room.Box(V(445,Side*160,163),V(18,16,151),Tar);
		Room.Box(V(435,Side*157,162),V(4,7,151),Black);
		Room.Box(V(354,Side*159,176),V(142,7,118),Tar);
		Room.Box(V(354,Side*155,176),V(131,3,107),0x394b47,Glass);
		Room.Box(V(213,Side*159,163),V(100,8,146),DeepEnamel,Panel);
		Room.Box(V(213,Side*154,213),V(81,2,25),Tar,Vent);
		Room.Sign(V(213,Side*154,167),72,35,90*Side,CabPlate);
		Room.Rod(V(172,Side*149,101),V(172,Side*149,194),2,Steel);
		// Wipers rest against the lower corners of the windscreen.
		Room.Rod(V(453,Side*69,103),V(453,Side*124,153),1.7,Tar);
		Room.Rod(V(451,Side*116,110),V(451,Side*132,196),1.4,Black);
	}
	Room.Box(V(99,159,176),V(44,7,44),Walnut,Wall);
	Room.Sign(V(99,155,176),41,41,90,Gauge);
	Room.Box(V(201,0,241),V(29,154,6),Tar);
	Room.Fx=UV(7,0);
	Room.Box(V(201,0,237),V(22,143,3),0xe1ddba);
	Room.Fx=UV(0,0);

	Room.Box(V(364,0,42),V(164,324,84),DeepEnamel,Panel);
	Room.Box(V(280,0,41),V(6,270,59),Tar,Vent);
	Room.Box(V(353,0,86),V(187,324,9),0x86a99a,Panel);
	Room.Box(V(260,0,86),V(10,324,10),Veneer,Wall);
	Room.Rod(V(255,-161,86),V(255,161,86),3,Steel);
	Room.Box(V(396,0,107),V(72,318,34),SeaEnamel,Panel);
	Room.Box(V(383,0,128),V(40,318,9),DeepEnamel);
	const FRotator Slope(-24,0,0);
	auto Screen=[&](FCarriageMesh& Mesh,V Center,double W,double H,int Art)
	{
		const V Across(0,W/2,0),Up=Slope.RotateVector(V(0,0,H/2));
		Room.Box(Center+Slope.Vector()*6,V(10,W+5,H+5),SeaEnamel,Panel,Slope);
		Room.Box(Center+Slope.Vector()*2,V(3.5,W+3,H+3),Tar,Plain,Slope);
		Mesh.Quad(Center-Across+Up,Center+Across+Up,Center+Across-Up,Center-Across-Up,Glow,Art);
	};
	Screen(Room,V(352,-120,110),64,33,Annunciator);
	Screen(Instruments,V(352,-54,110),60,35,Speedometer);
	Screen(Room,V(352,54,110),60,35,PressureDials);
	Screen(Room,V(352,120,110),62,35,Timetable);
	Room.Box(V(371,0,140),V(20,60,28),Black);
	Instruments.Sign(V(360,0,143),54,20,0,SpeedAlert);
	Lamp.Fx=UV(7,0);
	Lamp.Sign(V(359,0,143),54,20,0,SpeedAlert,0xe1b6ae);
	Lamp.Box(V(368,0,155),V(9,39,3),0xff1907);
	SpeedDisplay=Draw(Train,Instruments,Origin);
	Alert=Draw(Train,Lamp,Origin);

	// Master controller, guarded switches and radio handset.
	Room.Box(V(304,-91,94),V(61,57,8),DeepEnamel,Panel);
	Room.Box(V(304,-91,99),V(46,9,3),Black);
	Room.Rod(V(309,-91,99),V(320,-91,119),3,Steel);
	Room.Rod(V(320,-109,119),V(320,-73,119),5,0x392821,12);
	for (int32 End : {-109,-73}) Room.Box(V(320,End,119),V(8,2,8),AgedBrass);
	Room.Box(V(282,-91,99),V(16,49,2),Glow,Notches);
	Room.Box(V(303,78,92),V(49,72,4),Tar);
	for (int32 I=0; I<5; ++I)
	{
		const int32 Y=51+13*I;
		Room.Box(V(299,Y,95),V(19,9,3),Black);
		Room.Box(V(299,Y,98),V(14,7,4),I==3?CoachRed:Lining,Plain,FRotator(I==3?-12:12,0,0));
		Room.Box(V(318,Y,94),V(7,10,2),AgedBrass);
		Room.Fx=UV(7,0);
		Room.Box(V(318,Y,95),V(4,7,2),I==3?Gold:0x46b695);
		Room.Fx=UV(0,0);
	}
	Room.Box(V(306,137,95),V(59,26,10),DeepEnamel,Panel);
	Room.Box(V(306,137,108),V(46,13,7),0x2e241f);
	for (int32 X:{285,327}) Room.Box(V(X,137,105),V(14,19,11),Black);
	Room.Rod(V(285,130,105),V(285,121,94),1.5,Tar);
	Room.Rod(V(285,121,94),V(327,121,94),1.5,Tar);
	Room.Rod(V(327,121,94),V(327,126,94),1.5,Tar);
	for (int32 Loop=0;Loop<10;Loop++) Room.Rod(V(286+Loop*4,121,94),V(288+Loop*4,121,94),3,Tar);

	Room.Box(V(306,0,95),V(81,68,10),DeepEnamel,Panel);
	Room.Box(V(306,0,101),V(69,16,3),Black);
	for (int32 Side:{-1,1})
	{
		Room.Box(V(306,Side*26,101),V(72,10,2),Gold,Stripes);
		Room.Rod(V(275,Side*32,104),V(339,Side*32,104),2,Steel);
	}
	Room.Box(V(281,0,105),V(9,45,17),Tar,Plain,FRotator(-52,0,0));
	Room.Quad(V(283, -21,114),V(283,21,114),V(271,21,105),V(271,-21,105),Glow,BrakePlate);
	Draw(Train,Room,Origin);
	Block(Train,V(Cab+360,0,65),V(200,337,130));
	FCarriageMesh Lever;
	Lever.Rod(V(0,0,0),V(0,0,33),3,Steel);
	Lever.Rod(V(0,0,0),V(0,0,12),5,Tar);
	Lever.Rod(V(0,-19,33),V(0,19,33),6,Red,12);
	for (int32 Side:{-1,1}) Lever.Box(V(0,Side*19,33),V(10,3,10),0x70201a);
	Lever.Fx=UV(7,0);
	Lever.Rod(V(0,-14,33),V(0,14,33),6.2,0xd12616,12);
	Handle=Draw(Train,Lever,V(Cab+306,0,101));
}

void ALastService::UpdateRide(const FVector& Local, float DeltaSeconds)
{
	const bool Running=Phase==EJourney::Riding;
	Speed=Running?FMath::SmoothStep(0.f,4.5f,Elapsed):Phase==EJourney::Braking?1-FMath::SmoothStep(0.f,5.f,Elapsed):0;
	Distance+=Speed*DeltaSeconds*3890;
	if (Running && Distance<8400) Station->SetRelativeLocation(V(-Distance,0,0));
	else if (Station->IsVisible())
	{
		Station->SetVisibility(false,true);
		Station->SetRelativeLocation(V(0,0,-4000));
	}
	if (!Tunnel->IsVisible()) Tunnel->SetVisibility(true,true);
	Tunnel->SetRelativeLocation(V(DoorX-FMath::Fmod(Distance,3440.f),0,0));
	if (IsValid(Wheels))
	{
		Wheels->SetPitchMultiplier(.45f+.53f*Speed);
		Wheels->SetVolumeMultiplier(.05f+.44f*Speed);
	}
	ACharacter* Person=GetWorld()->GetFirstPlayerController()->GetCharacter();
	if (!Person) return;
	if (!Running)
	{
		UpdateImpact(*Person,DeltaSeconds);
		Drive->SetScalarParameterValue(TEXT("Travel"),FMath::Fmod(Distance,3440.f));
		return;
	}
	Blink=0;
	const bool Inside=Roof==ERoofState::Inside || Roof==ERoofState::Beyond;
	if (Inside) Car=FMath::Clamp(FMath::FloorToInt((Local.X+800)/Length),0,CarCount);
	UpdateTasks(Local,DeltaSeconds);
	if (Local.X>CrawlStart-160 || Crawling || Bolted) UpdateFinale(*Person,Local,DeltaSeconds);
	if (Car>Furthest)
	{
		Furthest=Car;
		if (Car>0)
		{
			Sound(Car%2 ? TEXT("Knock"):TEXT("Whisper"),.6f+Car*.045f,1.f-Car*.055f);
			Pulse=.9f;
			if (IsValid(Hum)) Hum->SetVolumeMultiplier(.26f+Car*.075f);
		}
		if (Car==3) Say(TEXT("Don't look up."),2.6f);
		if (Car==5) Say(TEXT("Excuse me... Have you seen the conductor?"),3);
		if (Car==7) Say(TEXT("My scarf. My satchel. They're all wearing my pass."),4);
	}
	if (!GhostGone && Local.X>=2*Length-755)
	{
		GhostGone=true;
		Pulse=1;
		Sound(TEXT("Slam"),.46f,.68f);
	}
	Ghost->SetVisibility(!GhostGone && Local.X>2*Length-1040);
	if (Running && Age>NextFlash)
	{
		NextFlash=Age+FMath::FRandRange(4.f,9.f);
		if (Inside && Car>0 && Car<CarCount-1 && !Keypad) Pulse=.7f;
	}
	for (int32 Index=0;Index<CarCount;Index++)
	{
		const float Gap=FMath::Abs(Local.X-(Index*Length+782));
		if (Index==CarCount-1 && Bolted) continue; // The hand on the handle drives this gate.
		const bool Near=Inside && Gap<178 && !GateLocked(Index);
		float& Open=GateAmount[Index];
		if (Near && Open==0) Sound(TEXT("Hiss"),.4f,1.12f);
		Open=FMath::FInterpConstantTo(Open,Near?1.f:0.f,DeltaSeconds,2.8f);
		Gates[Index]->SetRelativeLocation(V(Index*Length+782,Open*112,0));
		GateBlocks[Index]->SetCollisionEnabled(Open>.88f?ECollisionEnabled::NoCollision:ECollisionEnabled::QueryOnly);
	}
	Alert->SetVisibility(Bolted && FMath::Fmod(Age,.92f)<.5f);
	AtBrake=Bolted && LockTime>=LockDuration && Local.X>Cab+115 && FMath::Abs(Local.Y)<109;
	Handle->SetRelativeRotation(FRotator(-34,0,0));
	Drive->SetScalarParameterValue(TEXT("Pulse"),Pulse);
	Drive->SetScalarParameterValue(TEXT("Travel"),FMath::Fmod(Distance,3440.f));
}

void ALastService::BuildSuit(ACommuter* Person)
{
	FCarriageMesh Suit;
	for (int32 Side : {-1,1})
	{
		FCarriageMesh Leg,Arm;
		Leg.Box(V(3,0,-43),V(19,17,75),0x353a39,Fabric);
		Leg.Box(V(5,0,-74),V(21,16,18),GloveLeather);
		Leg.Box(V(10,0,-82),V(32,15,10),0x2f211d);
		Leg.Box(V(11,0,-87),V(33,15,3),Black);
		Person->Legs.Add(Draw(Person->GetRootComponent(),Leg,V(0,Side*10,0)));
		Arm.Box(V(6,0,-28),V(16,14,57),WinterCoat,Fabric,FRotator(12,0,0));
		Arm.Box(V(12,0,-54),V(17,15,7),0x424443,Fabric,FRotator(12,0,0));
		Arm.Box(V(14,0,-64),V(13,9,15),GloveLeather);
		Arm.Box(V(18,-Side*4,-63),V(6,5,9),0x523628,Plain,FRotator(28,0,0));
		if (Side==1) Satchel(Arm,V(14,0,-90),180);
		Person->Sleeves.Add(Draw(Person->GetRootComponent(),Arm,V(5,Side*25,33)));
	}
	Suit.Box(V(0,0,5),V(29,39,66),WinterCoat,Fabric);
	Suit.Box(V(15,0,0),V(3,6,54),0x242628);
	for (int32 Button : {-20,-8,4,16}) Suit.Box(V(17,0,Button),V(2,3,3),AgedBrass);
	for (int32 Side : {-1,1})
	{
		Suit.Box(V(15,Side*11,19),V(3,8,30),0x464849,Fabric,FRotator(0,0,-Side*18));
		Suit.Box(V(15,Side*12,-10),V(3,13,5),0x414344,Fabric);
	}
	Suit.Box(V(10,0,27),V(15,32,10),ScarfWool,Fabric);
	Suit.Box(V(20,-6,9),V(5,12,40),ScarfWool,Fabric,FRotator(7,0,-6));
	Suit.Box(V(22,-8,-7),V(5,12,2),0xb66254,Plain,FRotator(7,0,-6));
	Suit.Sign(V(18,11,14),14,9,180,Id);
	Draw(Person->GetRootComponent(),Suit);
}
