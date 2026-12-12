#pragma once

#include "CoreMinimal.h"
#include "ProceduralMeshComponent.h"

namespace Service
{
	using V = FVector;
	using UV = FVector2D;
	constexpr uint32 White = 0xf4f5e7, Steel = 0x919999, Tar = 0x191e25, Black = 0x070913;
	constexpr uint32 Blue = 0x17588c, Gold = 0xffbd42, Red = 0xe22820, Glow = 0xffffff;
	enum Art { Plain, Tile, Stone, Tactile, StationName, Overhead, Route, StationReverse, Board,
		Advert, Warning, PlatformNumber, TrainLogo, DoorMark, Glass, Fabric, Carpet, Panel,
		Reserved, Eye, Stain, ExitSign, Brake, Gauge, Face, Id, CabArrow, Poster, Display, Vent,
		Wall, Stripes, CarSigns, TripMap=41, RailEmblem, PlatformArrow, PillarDigits, OncomingSign=54, FleetPlate,
		PressureDials, Speedometer, SpeedAlert, Annunciator, Timetable, Notches, BrakePlate, CabPlate };
}

class FCarriageMesh
{
	using V = FVector;
	using UV = FVector2D;
	TArray<V> Points, Normals;
	TArray<int32> Indices;
	TArray<FColor> Colors;
	TArray<UV> Coords, Effects;
public:
	V Tint = V::OneVector;
	UV Fx = UV::ZeroVector;
	float Gain = 1;
	void Quad(V TopLeft, V TopRight, V BottomRight, V BottomLeft, uint32 Paint, int32 Tile = 0,
		float Shade = 1, float Bottom = 1, float Left = 1, float Right = 1)
	{
		const int32 Start = Points.Num();
		Points.Append({TopLeft, TopRight, BottomRight, BottomLeft});
		const V Normal = V::CrossProduct(BottomLeft - TopLeft, TopRight - TopLeft).GetSafeNormal();
		const float Values[] = {Left, Right, Right * Bottom, Left * Bottom};
		const V RGB((Paint >> 16) & 255, (Paint >> 8) & 255, Paint & 255);
		for (float Value : Values)
		{
			const V Shaded = RGB * Tint * (Gain * Shade * Value);
			Colors.Add(FColor(FMath::Clamp(int(Shaded.X),0,255), FMath::Clamp(int(Shaded.Y),0,255), FMath::Clamp(int(Shaded.Z),0,255)));
			Normals.Add(Normal);
			Effects.Add(Fx);
		}
		const UV Corner((Tile % 4) * .25, (Tile / 4) * .0625);
		Coords.Append({Corner+UV(.0008,.0007), Corner+UV(.2492,.0007), Corner+UV(.2492,.0618), Corner+UV(.0008,.0618)});
		Indices.Append({Start,Start+1,Start+2,Start,Start+2,Start+3});
	}
	void Sign(V Center, double Width, double Height, double Yaw, int32 Tile, uint32 Paint = 0xffffff, float Bottom = 1)
	{
		const V Across = FRotator(0,Yaw,0).RotateVector(V(0,Width*.5,0));
		const V Up(0,0,Height*.5);
		Quad(Center-Across+Up,Center+Across+Up,Center+Across-Up,Center-Across-Up,Paint,Tile,1,Bottom);
	}
	void Box(V Center, V Size, uint32 Paint, int32 Tile = 0, FRotator Rotation = FRotator::ZeroRotator, float Base = .8f)
	{
		const FRotationMatrix Matrix(Rotation);
		const V Forward = Matrix.GetUnitAxis(EAxis::X)*Size.X*.5;
		const V Across = Matrix.GetUnitAxis(EAxis::Y)*Size.Y*.5;
		const V Up = Matrix.GetUnitAxis(EAxis::Z)*Size.Z*.5;
		const V Near = Center-Forward, Far = Center+Forward;
		Quad(Near-Across+Up,Near+Across+Up,Near+Across-Up,Near-Across-Up,Paint,Tile,.94f,Base);
		Quad(Far+Across+Up,Far-Across+Up,Far-Across-Up,Far+Across-Up,Paint,Tile,.81f,Base);
		Quad(Far-Across+Up,Near-Across+Up,Near-Across-Up,Far-Across-Up,Paint,Tile,.98f,Base);
		Quad(Near+Across+Up,Far+Across+Up,Far+Across-Up,Near+Across-Up,Paint,Tile,.89f,Base);
		Quad(Far-Across+Up,Far+Across+Up,Near+Across+Up,Near-Across+Up,Paint,Tile);
		Quad(Near-Across-Up,Near+Across-Up,Far+Across-Up,Far-Across-Up,Paint,Tile,.68f);
	}
	void Rod(V Start, V End, double Radius, uint32 Paint, int32 Sides = 8)
	{
		V AxisA, AxisB;
		(End-Start).GetSafeNormal().FindBestAxisVectors(AxisA,AxisB);
		auto Offset = [&](double Angle) { return (AxisA*FMath::Cos(Angle)+AxisB*FMath::Sin(Angle))*Radius; };
		for (int32 Facet=0;Facet<Sides;Facet++)
		{
			const V First=Offset(UE_TWO_PI*Facet/Sides), Second=Offset(UE_TWO_PI*(Facet+1)/Sides);
			Quad(End+First,End+Second,Start+Second,Start+First,Paint,0,.76+.24*FMath::Cos(UE_TWO_PI*Facet/Sides));
		}
	}
	void Finish(UProceduralMeshComponent* Target, UMaterialInterface* Material)
	{
		Target->CreateMeshSection(0,Points,Indices,Normals,Coords,Effects,{}, {},Colors,{},false);
		Target->SetMaterial(0,Material);
		Target->SetCastShadow(false);
		Target->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
};

namespace Service
{
	// The platform and the collision sequence show opposite ends of the same service.
	constexpr uint32 CoachGreen=0x285849, CoachCream=0xedd6a2, CoachRed=0xb8402d, CoachRoof=0x858c86;
	constexpr double MotorLength=470;
	void MotorCab(FCarriageMesh& Mesh, bool Returning);
}
