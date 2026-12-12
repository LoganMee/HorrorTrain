#include "LastService.h"
#include "CarriageMesh.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"

using namespace Service;

namespace
{
	constexpr int32 Reach[] = {-1,1,-1};
	constexpr float GrabAt = 2.35f;
	constexpr float HitAt = 5.35f;
	constexpr uint32 Skin=0xb7af95, Uniform=0x203d35;
	int32 RowX(int32 Row) { return ALastService::CrawlStart+235+Row*414; }
	// The local X axis of a limb runs between its two joints.
	void LinkLimb(UProceduralMeshComponent* Piece,V A,V B)
	{
		Piece->SetRelativeLocationAndRotation(A,(B-A).Rotation());
		Piece->SetRelativeScale3D(V((B-A).Size()/50.,1,1));
	}
	void MakeHand(FCarriageMesh& Mesh,uint32 Paint,double Scale)
	{
		Mesh.Box(V(-6,0,0)*Scale,V(15,14,6)*Scale,Paint);
		for (int32 I=0;I<4;I++)
		{
			const double Y=(I-1.5)*3.4, Tip=-24+FMath::Abs(I-1)*1.6;
			Mesh.Rod(V(-11,Y,0)*Scale,V(Tip,Y*1.25,-1)*Scale,1.65*Scale,Paint);
			Mesh.Rod(V(Tip,Y*1.25,-1)*Scale,V(Tip-2,Y*1.25,-6)*Scale,1.45*Scale,Paint);
			Mesh.Box(V(Tip-2,Y*1.25,-6)*Scale,V(2.6,2.6,2)*Scale,Paint);
		}
		Mesh.Rod(V(-3,5,0)*Scale,V(-12,10,-3)*Scale,2.4*Scale,Paint);
	}
}

void ALastService::BuildFinale()
{
	// One breakaway aisle seat per row. The other three keep their mounting points.
	FCarriageMesh Frame,Seat;
	Seat.Box(V(0,0,0),V(62,66,12),Steel,Vent);
	Seat.Box(V(0,0,12),V(61,65,15),0x963e38,Fabric);
	Seat.Box(V(27,0,63),V(15,64,111),0x792826,Fabric,FRotator(-4,0,0));
	Seat.Box(V(33,0,63),V(7,66,111),0xb77a49,Wall,FRotator(-4,0,0));
	Seat.Box(V(30,0,119),V(21,66,6),0x704026,Wall);
	Seat.Box(V(18,0,99),V(4,58,3),0xc89b55);
	Seat.Rod(V(-26,-32,-2),V(-26,32,-2),4,0xb2a998);
	Seat.Box(V(-6,30,34),V(56,5,8),0x704026,Wall);
	for (int32 I=0;I<3;I++)
	{
		for (int32 Side:{-1,1})
		{
			Frame.Box(V(RowX(I),Side*145,38),V(28,22,76),Steel,Panel);
			Draw(Train,Seat,V(RowX(I),Side*102,82));
			auto* Inner=Draw(Train,Seat,V(RowX(I),Side*34,82));
			if (Side==Reach[I]) Benches.Add(Inner);
		}
		FCarriageMesh Strip;
		Strip.Fx=UV(7,0);
		Strip.Box(V(-34,0,79),V(6,115,7),0xff1c0c);
		for (int32 J=0;J<5;J++) Strip.Box(V(-32*J,0,2),V(10,103,2),0xc4100c);
		Warnings.Add(Draw(Train,Strip,V(RowX(I),Reach[I]*68,0)));
	}
	Draw(Train,Frame);
	Barrier=Block(Train,V(RowX(0)-88,0,99),V(9,340,198));
	for (int32 Side:{-1,1}) Block(Train,V(CrawlStart+700,Side*147,45),V(1410,36,90));
	FCarriageMesh Coat,Head,Sleeve,Forearm,Hand,Leg,Boot;
	Coat.Box(V(0,0,32),V(39,55,71),Uniform,Fabric);
	Coat.Box(V(-21,0,47),V(5,12,39),0x76181e,Plain,FRotator(7,0,0));
	Coat.Box(V(0,0,5),V(41,56,9),Black);
	Coat.Box(V(-22,0,5),V(4,10,7),Gold);
	Coat.Box(V(-21,17,49),V(2,12,6),Gold);
	Coat.Sign(V(-22.2,17,49),12,6,0,RailEmblem);
	for (int32 Side : {-1,1})
	{
		Coat.Box(V(0,Side*20,69),V(26,14,4),0x922d26);
		for (int32 I=0;I<3;I++) Coat.Box(V(-20,Side*11,20+I*10),V(4,3,3),0xc89b55);
	}
	Coat.Rod(V(0,0,57),V(-6,0,82),14,0x685f55);
	Pursuer=Draw(Train,Coat);
	Head.Box(V(0,0,-2),V(33,33,41),0x766b57);
	Head.Box(V(-16,0,0),V(7,30,33),Black);
	Head.Box(V(-20,0,-12),V(2,21,8),0x530e0c);
	for (int I=-3;I<=3;I++) Head.Box(V(-22,I*3,-10),V(2,1.6,5-I%2),Skin);
	Head.Rod(V(0,0,13),V(0,0,25),25,Uniform,16);
	Head.Box(V(0,0,24),V(33,36,3),Uniform);
	Head.Box(V(-21,0,12),V(27,46,4),Black);
	Head.Rod(V(0,0,14),V(0,0,21),25.5,0x982224,16);
	Head.Rod(V(0,0,21),V(0,0,22),25.6,Gold,16);
	Head.Box(V(-25,0,19),V(4,17,8),Gold);
	Head.Sign(V(-27.2,0,19),16,7,0,RailEmblem);
	Head.Fx=UV(7,0);
	for (int Side:{-1,1}) Head.Box(V(-21,Side*8,4),V(3,5,4),0xffcd74);
	FaceMesh=Draw(Train,Head);
	Sleeve.Rod(V(-4,0,0),V(53,0,0),11,Uniform);
	Forearm.Rod(V(-4,0,0),V(35,0,0),9,Uniform);
	Forearm.Rod(V(31,0,0),V(35,0,0),9.5,Gold);
	Forearm.Rod(V(35,0,0),V(52,0,0),7,Skin);
	MakeHand(Hand,Skin,1.4);
	Leg.Rod(V(-4,0,0),V(54,0,0),12,0x1b2b27);
	Boot.Box(V(-9,0,7),V(42,24,14),Black);
	FCarriageMesh Jacket,Palm;
	Jacket.Rod(V(-4,0,0),V(44,0,0),7,0x303235);
	Jacket.Rod(V(43,0,0),V(51,0,0),6,0x563927);
	MakeHand(Palm,0x392821,.8);
	for (int I=0;I<2;++I)
	{
		Upper[I]=Draw(Train,Sleeve);
		Lower[I]=Draw(Train,Forearm);
		Hands[I]=Draw(Train,Hand);
		Thigh[I]=Draw(Train,Leg);
		Shin[I]=Draw(Train,Leg);
		Shoes[I]=Draw(Train,Boot);
		Cuffs[I]=Draw(Train,Jacket);
		Grips[I]=Draw(Train,Palm);
	}
	PoseConductor(V(RowX(0)+168,0,0),0,0,0,0,0,0);
	// The retaining bar rests in a clip on the left of the doorway until grabbed.
	FCarriageMesh Brackets,Bar;
	Brackets.Box(V(0,-70,116),V(6,14,26),Tar);
	Brackets.Box(V(13,-70,116),V(5,9,24),Steel);
	for (int Z:{106,126}) Brackets.Box(V(7,-70,Z),V(13,9,5),Steel);
	for (int Z:{85,150}) Brackets.Box(V(0,75,Z),V(17,13,6),Steel);
	Draw(Train,Brackets,V(Cab,0,0));
	Bar.Box(V(0,0,0),V(6,87,7),0xd79942,Stripes);
	for (int S:{-1,1}) Bar.Box(V(0,S*42,0),V(8,5,9),Steel);
	Bolt=Draw(Train,Bar,V(Cab+5,75,117));
	Bolt->SetRelativeRotation(FRotator(0,0,90));

	FCarriageMesh FaceTrain;
	MotorCab(FaceTrain,true);
	Headlights=Draw(Train,FaceTrain,V(Cab+20485,0,0));
}

// Each pose is authored in the conductor's own space. Hands switch from the
// reach arc to sockets on the moving seat once his fingers hook the front rail.
void ALastService::PoseConductor(V Feet,float Bend,float ReachOut,float Grip,float Lift,float Facing,float Stride)
{
	const FRotator Turn(0,Facing,0);
	auto At=[&](V P){ return Feet+Turn.RotateVector(P); };
	const float Bob=FMath::Abs(Stride)*5;
	const V Hip(0,0,99-37*Bend+Bob);
	const FRotator Spine(12+90*Bend,Facing,0);
	Pursuer->SetRelativeLocationAndRotation(At(Hip),Spine);
	const V Neck=At(Hip)+Spine.RotateVector(V(-4,0,84));
	FaceMesh->SetRelativeLocationAndRotation(Neck,FRotator(3+6*Bend,Facing+Bend*FMath::Sin(GrabTime*5)*13,12*Bend*DangerSide));
	for (int I=0;I<2;++I)
	{
		const int S=2*I-1;
		const float Step=S*Stride;
		const V Foot=At(V(41*Step+S*17*Bend,S*20,FMath::Max(0.f,Step)*19));
		const V Knee=At(V(-13+18*Step-29*Bend,S*(19+6*Bend),51-22*Bend+12*FMath::Max(0.f,Step)));
		Shoes[I]->SetRelativeLocationAndRotation(Foot,Turn);
		LinkLimb(Thigh[I],At(Hip+V(0,S*16,0)),Knee);
		LinkLimb(Shin[I],Knee,Foot+V(0,0,11));
		const V Shoulder=At(Hip)+Spine.RotateVector(V(0,S*30,57));
		const V Rest=At(V(-25-43*Step,S*35,69+Bob+25*FMath::Abs(Step)));
		const V Probe=At(V(-113-197*ReachOut,S*(34-19*ReachOut)+DangerSide*ReachOut*18,21+20*ReachOut));
		V Wrist=FMath::Lerp(Rest,Probe,Bend);
		FRotator Palm(39*(1-Bend),Facing,0);
		if (Grip>0 && Strikes<3)
		{
			auto* Seat=Benches[Strikes];
			const FRotator Twist=Seat->GetRelativeRotation();
			Wrist=FMath::Lerp(Wrist,Seat->GetRelativeLocation()+Twist.RotateVector(V(-4,S*21,-13)),Grip);
			Palm=FMath::Lerp(Palm,Twist+FRotator(-18,0,0),Grip);
		}
		const V Elbow=FMath::Lerp(Shoulder,Wrist,.49)+Turn.RotateVector(V(15+13*Lift,S*12,-15+9*Bend));
		LinkLimb(Upper[I],Shoulder,Elbow);
		LinkLimb(Lower[I],Elbow,Wrist);
		Hands[I]->SetRelativeLocationAndRotation(Wrist,Palm);
	}
}
void ALastService::LockCab(ACharacter& Person,float Dt)
{
	if (LockTime>=LockDuration) return;
	const float Before=LockTime;
	LockTime+=Dt;
	const float T=LockTime;
	auto Ease=[T](float A,float B){return FMath::SmoothStep(A,B,T);};
	auto Cross=[=](float At){return Before<At && T>=At;};
	const float Turn=Ease(0,.48f), Return=Ease(5.96f,LockDuration);
	const float Close=Ease(1.04f,1.54f), Wedge=Ease(1.88f,2.56f);
	const float Stow=Ease(2.64f,3.1f);
	const float Shift=112*(1-Close);
	const float Rush=Ease(0,1.56f);
	const float GiveUp=Ease(5.38f,6.70f);
	if (Cross(1.52f)) Sound(TEXT("Slam"),1,.92f);
	if (Cross(2.45f)) Sound(TEXT("Latch"),1,.82f);
	float Shake=0,Windup=0,Strike=0;
	for (float Blow:{3.37f,4.19f,5.14f})
	{
		if (Cross(Blow)) { ++DoorHits; Sound(TEXT("Slam"),1.2f,.76f-.05f*DoorHits); Pulse=1; }
		const float Since=T-Blow;
		Windup+=Ease(Blow-.54f,Blow-.23f)-Ease(Blow+.04f,Blow+.39f);
		Strike+=Ease(Blow-.18f,Blow)-Ease(Blow+.02f,Blow+.26f);
		if (Since>=0 && Since<.47f) Shake+=FMath::Exp(-9*Since)*FMath::Sin(65*Since);
	}
	const V Feet(Cab-208+120*Rush-105*GiveUp,-15*(1-Rush),0);
	const float Gait=FMath::Sin(T*16)*(1-Ease(1.32f,1.58f)+GiveUp*.5f);
	PoseConductor(Feet,.065f*Rush+.045f*Strike,0,0,0,180,Gait);
	if (Windup>0)
	{
		for (int I=0;I<2;++I)
		{
			const int S=2*I-1;
			const V Shoulder=Upper[I]->GetRelativeLocation();
			const V Elbow=FMath::Lerp(Lower[I]->GetRelativeLocation(),Feet+V(-11+39*Strike,S*38,124),Windup);
			const V Wrist=FMath::Lerp(Hands[I]->GetRelativeLocation(),Feet+V(20+36*Strike,S*25,145-56*Strike),Windup);
			LinkLimb(Upper[I],Shoulder,Elbow);
			LinkLimb(Lower[I],Elbow,Wrist);
			Hands[I]->SetRelativeLocationAndRotation(Wrist,FRotator(39-111*Windup,180,0));
		}
	}
	const V Base(Cab,0,0);
	Gates.Last()->SetRelativeLocationAndRotation(Base+V(-18+6*Shake,Shift,0),FRotator(0,2*Shake,0));
	GateBlocks.Last()->SetCollisionEnabled(Close>.9f?ECollisionEnabled::QueryOnly:ECollisionEnabled::NoCollision);
	const V Bar=Base+V(5+2*Wedge+31*FMath::Sin(UE_PI*Wedge)+Shake*2,75-105*Wedge,117+16*FMath::Sin(UE_PI*Wedge));
	Bolt->SetRelativeLocationAndRotation(Bar,FRotator(0,0,90*(1-Wedge)));
	const float Aim=Ease(1.1f,1.65f)-Ease(2.68f,3.26f);
	const FRotator Behind(-9-12*Aim+Shake,180+10*Aim,Shake);
	auto* Player=GetWorld()->GetFirstPlayerController();
	Player->SetControlRotation(FMath::Lerp(FMath::Lerp(StartView,Behind,Turn),FRotator(-9,0,0),Return));
	// Left hand takes the bar out of its clip while the right drags the door.
	for (int I=0;I<2;++I)
	{
		const int S=1-2*I;
		const float Grab=I?Ease(.51f,.98f):Ease(1.31f,1.84f);
		const bool Visible=Grab>0 && Stow<1;
		Cuffs[I]->SetVisibility(Visible);
		Grips[I]->SetVisibility(Visible);
		const V Elbow=Base+V(78,S*32,97);
		const V Goal=I?Base+V(26,Shift-44,128):Bar+V(14,13*Wedge,-10*(1-Wedge));
		const V Wrist=FMath::Lerp(Base+V(71,S*31,88),Goal,Grab*(1-Stow));
		LinkLimb(Cuffs[I],Elbow,Wrist);
		Grips[I]->SetRelativeLocationAndRotation(Wrist,FRotator(5,0,65*S));
	}
	if (T>=LockDuration)
	{
		CastChecked<ACommuter>(&Person)->ShowSuit(true);
		Say(TEXT("The brake. Now."),3);
	}
}

void ALastService::UpdateFinale(ACharacter& Person,const FVector& Local,float Dt)
{
	auto* Player=GetWorld()->GetFirstPlayerController();
	ACommuter& Rider=*CastChecked<ACommuter>(&Person);
	const float X=Local.X;
	if (Bolted) { LockCab(Person,Dt); return; }
	if (Retry>0)
	{
		Retry=FMath::Max(0.f,Retry-Dt);
		Blink=1-FMath::SmoothStep(1.06f,1.34f,Retry);
		if (Retry>0) return;
		Strikes=0;
		GrabTime=ChaseTime=RunTime=0;
		DangerSide=0;
		for (int32 I=0;I<3;I++)
		{
			Warnings[I]->SetVisibility(false);
			Benches[I]->SetRelativeLocationAndRotation(V(RowX(I),Reach[I]*34,82),FRotator::ZeroRotator);
		}
		PoseConductor(V(RowX(0)+168,0,0),0,0,0,0,0,0);
		Person.SetActorLocation(V(DoorX+CrawlStart+4,0,33.15));
		Player->SetControlRotation(FRotator::ZeroRotator);
		Barrier->SetRelativeLocation(V(RowX(0)-88,0,99));
		Say(TEXT("Move to the unlit side before it reaches under."),3);
		return;
	}
	if (Strikes==3)
	{
		if (Crawling && X>RowX(2)+66)
		{
			Crawling=false;
			Posture(Person,88);
			Rider.Camera->SetRelativeLocation(V(9,0,72));
			Say(TEXT("The cab. Go!"),1.6f);
			Sound(TEXT("Whisper"),.74f);
			// Keep the player from walking backwards through the intact seat backs.
			Barrier->SetRelativeLocation(V(RowX(2)+35,0,99));
			Barrier->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		}
		if (Crawling) return;
		if (X>RowX(2)+207 || ChaseTime>0) ChaseTime+=Dt;
		const float Turn=FMath::SmoothStep(0.f,.68f,ChaseTime);
		const float Chase=FMath::SmoothStep(.42f,1.06f,ChaseTime);
		PoseConductor(V(RowX(2)+192+47*Chase,-66+51*Turn,0),.1f,0,0,0,
			-180*Turn,FMath::Sin(ChaseTime*17)*Turn*(1-Chase));
		if (X>Cab+76)
		{
			Bolted=true;
			StartView=Player->GetControlRotation();
			Person.GetCharacterMovement()->StopMovementImmediately();
			Person.SetActorLocation(V(DoorX+Cab+98,0,90.15));
			Rider.ShowSuit(false);
			CaptionTime=0;
		}
		return;
	}
	if (!Crawling)
	{
		if (X<CrawlStart) return;
		Posture(Person,31);
		Crawling=true;
		Person.GetCharacterMovement()->StopMovementImmediately();
		Say(TEXT("Under the seats. Stay out of the red."),3);
		Sound(TEXT("Whisper"));
	}
	if (X<CrawlStart-48 && DangerSide==0)
	{
		Posture(Person,88);
		Crawling=false;
		return;
	}
	const int32 Row=RowX(Strikes);
	if (!DangerSide)
	{
		if (Strikes>0 && RunTime<1.24f)
		{
			RunTime+=Dt;
			const float Move=FMath::SmoothStep(0.f,1.24f,RunTime);
			PoseConductor(V(Row-222+390*Move,Reach[Strikes-1]*66*(1-Move),0),.1f*(1-Move),0,0,0,
				180*FMath::Sin(UE_PI*Move),FMath::Sin(RunTime*15)*(1-Move));
			return;
		}
		if (X<Row-220) return;
		DangerSide=Reach[Strikes];
		Warnings[Strikes]->SetVisibility(true);
		Sound(TEXT("Latch"),.8f,.51f);
	}
	const float Prev=GrabTime;
	GrabTime+=Dt;
	auto Ease=[&](float A,float B){return FMath::SmoothStep(A,B,GrabTime);};
	const float ReachOut=Ease(1.58f,GrabAt)-Ease(GrabAt,2.66f);
	const float Grip=Ease(2.41f,2.68f)-Ease(3.08f,3.36f);
	const float Lift=Ease(2.69f,3.21f);
	const float Toss=Ease(3.08f,3.59f);
	const float Bend=Ease(.12f,1.09f)-.90f*Ease(2.69f,3.27f);
	const float Lean=Ease(.2f,1.35f);
	const V Position(Row+65*Lift+22*Toss,DangerSide*(34+74*Toss),82+61*Lift-107*Toss);
	Benches[Strikes]->SetRelativeLocationAndRotation(Position,FRotator(-52*Lift-38*Toss,0,DangerSide*22*(Lift-Toss)));
	PoseConductor(V(Row+168-29*Lean+53*Toss,DangerSide*(32*Lean+34*Lift),0),Bend,ReachOut,Grip,Lift,0,0);
	if (Prev<GrabAt && GrabTime>=GrabAt)
	{
		Warnings[Strikes]->SetVisibility(false);
		if (X<Row-238)
		{
			DangerSide=0;
			GrabTime=0;
			PoseConductor(V(Row+168,0,0),0,0,0,0,0,0);
			return;
		}
		if (DangerSide*Local.Y>-22)
		{
			Caught++;
			Retry=1.35f;
			Pulse=1;
			Person.GetCharacterMovement()->StopMovementImmediately();
			Sound(TEXT("Tear"),1.f,.62f);
			return;
		}
	}
	if (Prev<2.54f && GrabTime>=2.54f) Sound(TEXT("Tear"),1.f,.86f+.1f*Strikes);
	if (Toss>=1)
	{
		Sound(TEXT("Slam"),.52f,.76f);
		DangerSide=0;
		GrabTime=RunTime=0;
		Strikes++;
		if (Strikes==3) Barrier->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		else Barrier->SetRelativeLocation(V(RowX(Strikes)-88,0,99));
	}
}

void ALastService::UpdateImpact(ACharacter& Person,float DeltaSeconds)
{
	const float T=Elapsed;
	Person.GetCharacterMovement()->StopMovementImmediately();
	const float A=FMath::SmoothStep(0.f,.8f,T);
	V P=Person.GetActorLocation();
	P.Y=FMath::FInterpTo(P.Y,0.f,DeltaSeconds,6.f);
	P.X=FMath::FInterpTo(P.X,DoorX+Cab+190,DeltaSeconds,6.f);
	Person.SetActorLocation(P);
	Handle->SetRelativeRotation(FRotator(FMath::Lerp(-34.f,41.f,FMath::SmoothStep(0.f,.43f,T)),0,0));
	const float Tremor=FMath::SmoothStep(3.4f,HitAt,T);
	const float Tilt=-12.f+11.f*FMath::SmoothStep(.54f,1.64f,T);
	const float Push=FMath::SmoothStep(.55f,2.35f,T);
	UCameraComponent* Eyes=CastChecked<ACommuter>(&Person)->Camera;
	Eyes->SetRelativeLocation(V(9+67*Push,0,72+27*A));
	Eyes->SetFieldOfView(FMath::Lerp(NormalFOV,68.f,Push));
	GetWorld()->GetFirstPlayerController()->SetControlRotation(FMath::Lerp(StartView,FRotator(Tilt,0,Tremor*1.55*FMath::Sin(T*27)),A));
	// Two hundred metres of separation. Only the lamps penetrate the fog until
	// the final fraction of a second; the horn swells right through the impact.
	const float Remaining=FMath::Clamp((HitAt-T)/(HitAt-.68f),0.f,1.f);
	const float Range=20000*Remaining;
	Drive->SetScalarParameterValue(TEXT("CabFog"),FMath::SmoothStep(.08f,1.27f,T));
	Drive->SetScalarParameterValue(TEXT("TrainRange"),T>.68f?Range+184:0.f);
	Headlights->SetVisibility(T>.68f);
	Headlights->SetRelativeLocation(V(Cab+485+Range,0,0));
	if (T>=2.14f && T-DeltaSeconds<2.14f) Sound(TEXT("Horn"),1.75f,1.13f);
	if (T>=HitAt) Enter(EJourney::Credits);
}
