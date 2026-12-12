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
void Seat(FCarriageMesh& Mesh, double X, double Y, int32 Facing, uint32 Color, bool Inverted)
{
	const int32 Flip=Inverted?-1:1;
	auto Part=[&](double Along,double Across,double Z,double Depth,double Width,double Height,uint32 Paint,int32 Pattern=Plain,double Tilt=0.)
	{
		Mesh.Box(V(X+Along*Facing,Y+Across,Inverted?247-Z:Z),V(Depth,Width,Height),Paint,Pattern,FRotator(Tilt*Facing*Flip,0,Inverted?180:0));
	};
	Part(-4,0,3,53,50,5,0x20222b);
	Part(-5,0,21,23,27,36,0x444756);
	Part(1,0,40,52,52,11,0x2a3140);
	Part(3,0,47,52,49,10,Color,Fabric);
	Part(-23,0,83,11,51,87,0x414c5b,Plain,7);
	Part(-16,0,83,11,48,85,Color,Fabric,7);
	Part(-19,0,116,15,49,23,Color,Fabric,7);
	Part(-20,0,120,16,34,19,White,Panel,7);
	Part(-29,0,88,4,42,36,0x919ca2,Plain,7);
	Part(-32,0,89,2,38,31,0xbec1ba,Panel,7);
	Part(-34,0,105,2,9,3,Tar);
	Part(-26,0,58,4,39,18,0x252b37,Vent,7);
	Part(-29,3,66,2,25,9,0xe1ded1,Route,7);
	for (int32 Arm : {-1,1})
	{
		Part(-12,Arm*25,56,8,4,28,Steel);
		Part(2,Arm*25,68,41,5,5,0x29313b);
	}
}

void Silhouette(FCarriageMesh& Mesh, double X, double Y, double Height, bool Eyes)
{
	const double Shoulder=Height-35;
	Mesh.Box(V(X,Y,Shoulder*.68),V(23,40,Shoulder*.64),0x11141b);
	for (int32 Side : {-1,1})
	{
		Mesh.Rod(V(X,Y+Side*9,1),V(X,Y+Side*10,Shoulder*.47),8,Black);
		Mesh.Rod(V(X,Y+Side*28,Shoulder*.27),V(X,Y+Side*20,Shoulder-6),6,0x13151a);
		Mesh.Rod(V(X,Y,Shoulder-4),V(X,Y+Side*21,Shoulder-9),9,0x15151d);
	}
	Mesh.Rod(V(X,Y,Shoulder-5),V(X,Y,Height-6),10,Black);
	Mesh.Box(V(X,Y,Height-13),V(23,21,22),0x090c12,Plain,FRotator(0,0,11));
	if (Eyes) Mesh.Sign(V(X-12,Y,Height-14),19,21,0,Face);
}

void SideDoors(FCarriageMesh& Door, int32 Side)
{
	Door.Box(V(0,0,112),V(74,9,225),0xb4bab6,Panel);
	Door.Box(V(0,0,155),V(47,12,85),Tar);
	Door.Box(V(0,0,155),V(41,13,78),0x617583,Glass);
	Door.Box(V(-Side*35,0,112),V(4,14,224),Tar);
	Door.Box(V(0,-5,76),V(73,1,21),Blue);
	Door.Box(V(0,-5,58),V(73,1,5),Blue);
	Door.Sign(V(0,5,87),48,20,-90,Warning);
}

void Partition(FCarriageMesh& Door, double X, int32 Facing, int32 Label, bool HasHandle)
{
	Door.Box(V(X,0,104),V(8,111,208),0x919b9b,Panel);
	Door.Box(V(X,0,136),V(10,68,96),Tar);
	Door.Box(V(X,0,136),V(11,61,90),0x405369,Glass);
	Door.Sign(V(X-6*Facing,0,63),73,27,Facing>0?0:180,Label);
	Door.Box(V(X-5*Facing,-43*Facing,102),V(3,9,39),Tar);
	if (HasHandle) Door.Box(V(X-8*Facing,-43*Facing,102),V(4,5,32),Steel);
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
	for (int32 Side : {-1,1})
	{
		Bore.Box(V(8000,Side*415,240),V(24000,12,900),0x131a26,Wall);
		for (int32 Wire=0;Wire<5;Wire++) Bore.Box(V(7400,Side*375,52+Wire*22),V(22100,9,3),0x2a3037);
		for (int32 Index=-3;Index<24;Index++)
		{
			const int32 X=Index*860+Side*158;
			Bore.Box(V(X,Side*340,130),V(24,12,512),0x333541);
			Bore.Box(V(X,Side*314,155),V(260,19,37),Tar);
			Bore.Fx=UV(7,0);
			Bore.Box(V(X,Side*300,155),V(242,10,16),Index%4?0xc9e6fc:0xff7133);
			Bore.Box(V(X,Side*350,447),V(215,12,12),Index%4?0x799295:0xe55421);
			Bore.Fx=UV(0,0);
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
			Bore.Fx=UV(7,0);
			Bore.Box(V(X-63,Side*188,445),V(6,14,9),0xed6616);
			Bore.Fx=UV(0,0);
		}
	}
	Bore.Box(V(8000,0,660),V(24000,816,12),0x141824,Wall);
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
		Mesh.Box(V(Along,0,-5),V(160,345,10),Index==4?0xbcc4ba:0x4a525e,Index==4?Stone:Carpet);
		if (X+Along==VentX || X+Along==Hatch)
		{
			for (int32 EdgeSide : {-1,1})
			{
				Mesh.Box(V(Along,EdgeSide*110,250),V(160,114,8),0xced5cc,Panel);
				Mesh.Box(V(Along+EdgeSide*68,0,250),V(24,106,8),Gold,Stripes);
			}
		}
		else
		{
			Mesh.Box(V(Along,0,250),V(160,334,8),0xced5cc,Panel);
			Mesh.Box(V(Along,0,244),V(104,57,4),0x879293,Vent);
		}
		for (int32 Side : {-1,1})
		{
			Mesh.Box(V(Along,Side*44,1),V(160,3,1),Index==4?Gold:0x837d6b);
			Mesh.Box(V(Along,Side*82,241),V(160,29,10),0x596064);
			Mesh.Fx=UV(3,Index);
			Mesh.Box(V(Along,Side*82,235),V(153,23,3),Glow);
			Mesh.Fx=UV(2,Index);
			Mesh.Box(V(Along,Side*130,222),V(160,77,8),0xbac5c4,Panel,FRotator(0,0,Side*26));
			if (Entry && Side==-1)
			{
				Mesh.Box(V(0,-167,238),V(160,14,30),Steel);
				Mesh.Box(V(0,-165,268),V(160,14,32),White);
				Mesh.Box(V(0,-151,282),V(160,28,28),White,Plain,FRotator(0,0,-38));
				Mesh.Box(V(0,-176,245),V(160,4,18),Tar);
				Mesh.Fx=UV(7,0);
				Mesh.Box(V(0,-179,245),V(122,4,5),0xff9c28);
				Mesh.Fx=UV(2,Index);
				for (int32 Jamb : {-1,1}) Mesh.Box(V(Jamb*77,-167,110),V(6,15,220),Steel);
				continue;
			}
			Mesh.Box(V(Along,Side*166,45),V(160,13,90),White,Panel);
			Mesh.Box(V(Along,Side*166,225),V(160,13,65),White,Panel);
			Mesh.Box(V(Along,Side*165,262),V(160,14,44),White);
			Mesh.Box(V(Along,Side*151,282),V(160,28,28),White,Plain,FRotator(0,0,Side*38));
			Mesh.Box(V(Along,Side*174,76),V(160,3,21),Blue);
			Mesh.Box(V(Along,Side*174,58),V(160,3,5),Blue);
			Mesh.Box(V(Along,Side*157,85),V(160,13,6),0x778589);
			for (int32 End : {-1,1})
			{
				Mesh.Box(V(Along+End*67,Side*166,141),V(26,14,104),White);
				Mesh.Box(V(Along+End*53,Side*165,141),V(6,16,102),Tar);
				Mesh.Box(V(Along,Side*165,141+End*48),V(107,16,7),Tar);
				Mesh.Box(V(Along+End*48,Side*165,141+End*42),V(14,14,10),Tar,Plain,FRotator(38,0,0));
			}
			Mesh.Box(V(Along,Side*132,198),V(160,54,4),0x919897,Vent);
			Mesh.Rod(V(Along-80,Side*103,199),V(Along+80,Side*103,199),2,White);
			Mesh.Rod(V(Along-74,Side*105,199),V(Along-74,Side*127,231),2,Steel);
			Mesh.Sign(V(Along,Side*101,201),47,10,Side*90,Reserved);
			if (Index==6 || Index==8) Mesh.Sign(V(Along,Side*154,140),100,89,Side*90,Index==6?Eye:Stain,0xbda79b);
		}
	}
	for (int32 End : {-1,1})
	{
		Mesh.Box(V(End*760,0,-6),V(80,335,12),0x5a6067,Vent);
		// Keep the underside above the destination and call displays (top at 242 cm).
		Mesh.Box(V(End*760,0,248),V(80,348,10),Steel);
		for (int32 Side : {-1,1}) Mesh.Box(V(End*760,Side*166,132),V(80,14,310),White,Panel);
	}
	if (Index==0)
	{
		for (int32 Side : {-1,1})
		{
			Mesh.Box(V(-788,Side*111,115),V(20,114,230),0xc2cbc7,Panel);
			Mesh.Box(V(-775,Side*56,106),V(7,7,212),Tar);
			Mesh.Sign(V(-777,Side*108,147),78,46,180,Side>0?Route:Warning);
		}
		Mesh.Box(V(-788,0,228),V(20,336,42),0xa4aeae);
		Mesh.Sign(V(-776,0,226),137,26,180,Display);
		Partition(Mesh,-785,-1,Warning,true);
		Mesh.Box(V(0,0,-21),V(1598,343,27),0x414957,Panel);
		Mesh.Box(V(0,0,273),V(1590,306,34),White,Panel);
		Mesh.Sign(V(160,-174,223),88,37,90,TrainLogo);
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
				Mesh.Box(V(Along,Side*111,123),V(43,43,246),White,Tile);
				Mesh.Box(V(Along,Side*111,116),V(45,45,15),0x126575);
				int32 Digit=2;
				for (int32 I=0;I<4;I++) if (Row==CodeRows[I] && Side==(I%2?1:-1)) Digit=Code[I];
				Mesh.Sign(V(Along-22,Side*111,155),39,58,0,PillarDigits+Digit);
				Mesh.Sign(V(Along+22,Side*111,155),39,58,180,PillarDigits+Digit);
				Mesh.Sign(V(Along,Side*89,155),39,58,Side*90,PillarDigits+Digit);
				Mesh.Box(V(Along,Side*61,1),V(126,30,1),Gold,Tactile);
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
				for (int32 SeatIndex=0;SeatIndex<2;SeatIndex++) Seat(Mesh,Along,Side*(73+SeatIndex*54),Facing,Index==6?0x944338:0x34597f,Index==3);
				if (Index==6 && (Row+Side)%3==0) Silhouette(Mesh,Along-9,Side*128,153,true);
				if (Index==7)
				{
					Silhouette(Mesh,Along-8,Side*77,156,false);
					Mesh.Box(V(Along-21,Side*77,101),V(2,6,37),Red);
					Mesh.Sign(V(Along-22,Side*89,107),18,11,0,Id);
					Mesh.Box(V(Along-12,Side*129,70),V(11,40,34),0x704334,Panel);
					Mesh.Box(V(Along-12,Side*129,89),V(4,14,5),Gold);
				}
			}
			if (Index==8) continue;
			Block(Train,V(X+Along,Side*(Index==4?116:103),Index==3?182:63),V(Index==4?45:83,Index==4?45:110,127));
		}
		Mesh.Box(V(782,Side*111,116),V(29,114,232),0xc2cbc7,Panel);
		Mesh.Box(V(765,Side*56,106),V(7,7,212),Tar);
		Mesh.Box(V(764,Side*60,108),V(4,3,215),Steel);
		Mesh.Sign(V(766,Side*109,153),76,45,0,Side<0?CarSigns+Index:Route);
		Mesh.Sign(V(766,Side*109,86),49,60,0,Side<0?Warning:Index>=5?Eye:Advert);
		Block(Train,V(X+782,Side*111,117),V(28,114,235));
	}
	Mesh.Box(V(781,0,228),V(32,336,42),0xa4aeae);
	if (Index==0)
	{
		Mesh.Box(V(MapX+6,0,MapZ),V(10,128,36),0x323c43,Panel);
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
		Door.Box(V(-21,0,121),V(24,331,242),0xd0d7d7,Tile);
		Door.Box(V(-34,0,121),V(4,331,14),0x187c86);
		Door.Sign(V(-37,0,171),164,64,0,StationName);
	}
	else Partition(Door,0,1,Index==CarCount-1?ExitSign:DoorMark,Index!=1);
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
			Seat(Mesh,VentX-X,0,1,0x375c8d,false);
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
	Room.Box(V(212,0,-6),V(474,346,12),0x42454b,Carpet);
	Room.Box(V(212,0,250),V(474,346,12),0x697575,Panel);
	Room.Box(V(445,0,45),V(14,343,90),0x414951,Panel);
	Room.Box(V(445,0,243),V(18,345,14),Tar);
	Room.Box(V(422,0,237),V(37,316,5),0x303842);
	for (int32 Side:{-1,1})
	{
		Room.Box(V(212,Side*167,121),V(474,10,250),0x778184,Panel);
		Room.Box(V(445,Side*160,163),V(18,16,151),Tar);
		Room.Box(V(435,Side*157,162),V(4,7,151),Black);
		Room.Box(V(354,Side*159,176),V(142,7,118),Tar);
		Room.Box(V(354,Side*155,176),V(131,3,107),0x374859,Glass);
		Room.Box(V(213,Side*159,163),V(100,8,146),0x43515a,Panel);
		Room.Box(V(213,Side*154,213),V(81,2,25),Tar,Vent);
		Room.Sign(V(213,Side*154,167),72,35,90*Side,CabPlate);
		Room.Rod(V(172,Side*149,101),V(172,Side*149,194),2,Steel);
		// Wipers rest against the lower corners of the windscreen.
		Room.Rod(V(453,Side*69,103),V(453,Side*124,153),1.7,Tar);
		Room.Rod(V(451,Side*116,110),V(451,Side*132,196),1.4,Black);
	}
	Room.Box(V(201,0,241),V(29,154,6),Tar);
	Room.Fx=UV(7,0);
	Room.Box(V(201,0,237),V(22,143,3),0xb7d3db);
	Room.Fx=UV(0,0);

	Room.Box(V(364,0,42),V(164,324,84),0x323d43,Panel);
	Room.Box(V(280,0,41),V(6,270,59),Tar,Vent);
	Room.Box(V(353,0,86),V(187,324,9),0x647074,Panel);
	Room.Rod(V(260,-161,86),V(260,161,86),5,Tar);
	Room.Box(V(396,0,107),V(72,318,34),0x30404a);
	Room.Box(V(383,0,128),V(40,318,9),Tar);
	const FRotator Slope(-24,0,0);
	auto Screen=[&](FCarriageMesh& Mesh,V Center,double W,double H,int Art)
	{
		const V Across(0,W/2,0),Up=Slope.RotateVector(V(0,0,H/2));
		Room.Box(Center+Slope.Vector()*4,V(7,W+4,H+4),Tar,Plain,Slope);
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
	Room.Box(V(304,-91,94),V(61,57,8),Tar,Panel);
	Room.Box(V(304,-91,99),V(46,9,3),Black);
	Room.Rod(V(309,-91,99),V(320,-91,119),3,Steel);
	Room.Rod(V(320,-109,119),V(320,-73,119),5,Black,12);
	Room.Box(V(282,-91,99),V(16,49,2),Glow,Notches);
	Room.Box(V(303,78,92),V(49,72,4),Tar);
	for (int32 I=0; I<5; ++I)
	{
		const int32 Y=51+13*I;
		Room.Box(V(299,Y,95),V(19,9,3),Black);
		Room.Box(V(299,Y,98),V(14,7,4),0x5a6a73,Plain,FRotator(I==3?-12:12,0,0));
		Room.Fx=UV(7,0);
		Room.Box(V(318,Y,95),V(4,7,2),I==3?Gold:0x46b695);
		Room.Fx=UV(0,0);
	}
	Room.Box(V(306,137,95),V(59,26,10),0x364148);
	Room.Box(V(306,137,108),V(46,13,7),Tar);
	for (int32 X:{285,327}) Room.Box(V(X,137,105),V(14,19,11),Black);

	Room.Box(V(306,0,95),V(81,68,10),0x3c4144,Panel);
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
		if (Car==7) Say(TEXT("My tie. My briefcase. They're all wearing my pass."),4);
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
		const bool Near=Inside && Gap<178 && !GateLocked(Index);
		float& Open=GateAmount[Index];
		if (Near && Open==0) Sound(TEXT("Hiss"),.4f,1.12f);
		Open=FMath::FInterpConstantTo(Open,Near?1.f:0.f,DeltaSeconds,2.8f);
		Gates[Index]->SetRelativeLocation(V(Index*Length+782,Open*112,0));
		GateBlocks[Index]->SetCollisionEnabled(Open>.88f?ECollisionEnabled::NoCollision:ECollisionEnabled::QueryOnly);
	}
	Alert->SetVisibility(Bolted && FMath::Fmod(Age,.92f)<.5f);
	AtBrake=Bolted && LockTime>=4.4f && Local.X>Cab+115 && FMath::Abs(Local.Y)<109;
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
		Leg.Box(V(3,0,-43),V(19,17,75),0x262936,Fabric);
		Leg.Box(V(10,0,-82),V(32,15,10),0x211e20);
		Leg.Box(V(11,0,-87),V(33,15,3),Black);
		Person->Legs.Add(Draw(Person->GetRootComponent(),Leg,V(0,Side*10,0)));
		Arm.Box(V(6,0,-28),V(14,12,57),0x272e39,Fabric,FRotator(12,0,0));
		Arm.Box(V(12,0,-57),V(12,10,5),White);
		Arm.Box(V(14,0,-64),V(13,8,12),0xc98860);
		if (Side==1)
		{
			Arm.Box(V(14,0,-90),V(43,10,30),0x633f30,Panel);
			Arm.Box(V(14,0,-73),V(16,5,6),0x221915);
			Arm.Box(V(14,0,-76),V(42,11,2),0x251914);
			for (int32 Latch : {-1,1}) Arm.Box(V(14+Latch*14,0,-76),V(4,12,3),0xbc9751);
		}
		Person->Sleeves.Add(Draw(Person->GetRootComponent(),Arm,V(5,Side*25,33)));
	}
	Suit.Box(V(0,0,11),V(28,36,54),0x29303e,Fabric);
	Suit.Box(V(15,0,24),V(2,15,28),White);
	Suit.Box(V(21,0,18),V(2,7,41),0xb82832,Plain,FRotator(16,0,0));
	for (int32 Side : {-1,1}) Suit.Box(V(16,Side*10,19),V(3,7,33),0x41485b,Fabric,FRotator(0,0,-Side*18));
	Draw(Person->GetRootComponent(),Suit);
}
