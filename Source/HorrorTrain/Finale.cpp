#include "LastService.h"
#include "CarriageMesh.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"

using namespace Service;

namespace
{
	constexpr int32 Reach[] = {-1,1,-1};
	constexpr float GrabAt = 2.35f;
	constexpr float HitAt = 5.35f;
	int32 RowX(int32 Row) { return ALastService::CrawlStart+235+Row*414; }
}

void ALastService::BuildFinale()
{
	// Each seat frame leaves a 76 cm passage under the cushions.
	FCarriageMesh Row;
	for (int32 Side:{-1,1})
	{
		Row.Box(V(0,Side*145,38),V(28,22,76),Steel,Panel);
		for (int32 N=0;N<2;N++)
		{
			const int Y=Side*(34+N*68);
			Row.Box(V(0,Y,82),V(62,66,12),Steel,Vent);
			Row.Box(V(0,Y,94),V(61,65,15),0x624050,Fabric);
			Row.Box(V(27,Y,145),V(15,64,111),0x75333a,Fabric,FRotator(-4,0,0));
			Row.Box(V(23,Y,189),V(18,41,32),0xb7a994,Panel);
			Row.Box(V(-6,Y+Side*30,116),V(56,7,8),Steel);
		}
	}
	Row.Rod(V(-26,-143,80),V(-26,143,80),4,0xb2a998);
	for (int32 I=0;I<3;I++)
	{
		Benches.Add(Draw(Train,Row,V(RowX(I),0,0)));
		FCarriageMesh Strip;
		Strip.Fx=UV(7,0);
		Strip.Box(V(-34,0,79),V(6,115,7),0xff1c0c);
		for (int32 J=0;J<5;J++) Strip.Box(V(-32*J,0,2),V(10,103,2),0xc4100c);
		Warnings.Add(Draw(Train,Strip,V(RowX(I),Reach[I]*68,0)));
	}
	Barrier=Block(Train,V(RowX(0)-38,0,99),V(9,340,198));
	for (int32 Side:{-1,1}) Block(Train,V(CrawlStart+700,Side*147,45),V(1410,36,90));
	FCarriageMesh Monster;
	const uint32 Skin=0x918c80, Uniform=0x111720;
	Monster.Box(V(0,0,127),V(46,64,107),Uniform,Fabric,FRotator(18,0,0));
	Monster.Box(V(-24,0,140),V(7,15,64),0x771919,Plain,FRotator(18,0,0));
	Monster.Rod(V(-15,0,164),V(-43,0,183),14,Skin);
	Monster.Rod(V(-45,0,164),V(-52,0,207),18,Skin,10);
	Monster.Box(V(-69,0,178),V(6,22,26),Black);
	Monster.Rod(V(-52,0,201),V(-52,0,217),26,Uniform,16);
	Monster.Box(V(-78,0,202),V(25,50,4),Black);
	Monster.Box(V(-77,0,209),V(5,13,8),Gold);
	for (int32 Side:{-1,1})
	{
		Monster.Rod(V(0,Side*19,96),V(28,Side*42,8),14,Uniform);
		Monster.Rod(V(0,Side*32,158),V(-19,Side*70,98),12,Uniform);
		Monster.Rod(V(-19,Side*70,98),V(-49,Side*68,29),8,Skin);
		Monster.Fx=UV(7,0);
		Monster.Box(V(-70,Side*9,193),V(5,5,3),0xffcf8a);
		Monster.Fx=UV(0,0);
	}
	Pursuer=Draw(Train,Monster,V(RowX(0)+180,0,0));
	FCarriageMesh Arm;
	Arm.Rod(V(0,0,0),V(245,0,14),9,Skin,10);
	Arm.Box(V(-12,0,0),V(37,41,14),Skin);
	for (int32 I=-2;I<=2;I++)
	{
		Arm.Rod(V(-20,I*8,0),V(-60,I*14,-11),3.8,Skin);
		Arm.Rod(V(-60,I*14,-11),V(-68,I*13,-24),3,0xc8b8a4);
	}
	Claw=Draw(Train,Arm);
	FCarriageMesh Lock;
	Lock.Box(V(0,0,0),V(6,93,10),Gold,Stripes);
	Lock.Rod(V(2,-28,0),V(14,-28,0),4,Steel);
	Bolt=Draw(Train,Lock,V(Cab+1,86,119));

	FCarriageMesh FaceTrain;
	FaceTrain.Box(V(206,0,133),V(370,344,320),White,Panel);
	FaceTrain.Box(V(12,0,120),V(45,334,193),White);
	FaceTrain.Box(V(0,0,225),V(28,318,106),0x0d1623);
	FaceTrain.Box(V(-13,0,219),V(7,9,105),Steel);
	FaceTrain.Box(V(-11,0,114),V(12,339,32),Blue);
	for (int32 Side:{-1,1})
	{
		FaceTrain.Box(V(112,Side*73,-40),V(164,29,24),Tar);
		FaceTrain.Box(V(-17,Side*108,182),V(32,78,44),Tar);
		FaceTrain.Fx=UV(7,0);
		FaceTrain.Box(V(-35,Side*108,182),V(7,61,27),0xfffce4);
		FaceTrain.Box(V(-18,Side*135,262),V(5,28,7),0xffc063);
		FaceTrain.Fx=UV(0,0);
	}
	FaceTrain.Fx=UV(7,0);
	FaceTrain.Sign(V(-20,0,242),108,47,0,OncomingSign);
	Headlights=Draw(Train,FaceTrain,V(Cab+5800,0,0));
}

void ALastService::UpdateFinale(ACharacter& Person,const FVector& Local,float Dt)
{
	APlayerController* Player=GetWorld()->GetFirstPlayerController();
	const float X=Local.X;
	if (Bolted)
	{
		if (LockTime>=4.4f) return;
		const float Before=LockTime;
		LockTime+=Dt;
		const float Turn=FMath::SmoothStep(0.f,.42f,LockTime)-FMath::SmoothStep(3.55f,4.4f,LockTime);
		Player->SetControlRotation(FRotator(-15*Turn,180*Turn,0));
		Bolt->SetRelativeLocation(V(Cab+1,86-61*FMath::SmoothStep(.45f,.72f,LockTime),119));
		if (Before<.46f && LockTime>=.46f) Sound(TEXT("Latch"));
		for (float Blow:{1.15f,2.04f})
		{
			if (Before<Blow && LockTime>=Blow) { Sound(TEXT("Slam"),1.15f,.64f); Pulse=1; }
		}
		if (LockTime>=4.4f) Say(TEXT("No conductor. Just the brake."),3);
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
	if (Retry>0)
	{
		Retry=FMath::Max(0.f,Retry-Dt);
		Blink=1-FMath::SmoothStep(1.06f,1.34f,Retry);
		if (Retry>0) return;
		Claw->SetVisibility(false);
		Strikes=0;
		GrabTime=0;
		DangerSide=0;
		for (int32 I=0;I<3;I++)
		{
			Warnings[I]->SetVisibility(false);
			Benches[I]->SetRelativeLocationAndRotation(V(RowX(I),0,0),FRotator::ZeroRotator);
		}
		Pursuer->SetRelativeLocation(V(RowX(0)+180,0,0));
		Person.SetActorLocation(V(DoorX+CrawlStart+4,0,33.15));
		Player->SetControlRotation(FRotator::ZeroRotator);
		Barrier->SetRelativeLocation(V(RowX(0)-38,0,99));
		Say(TEXT("Move to the unlit side before it reaches under."),3);
		return;
	}
	if (Strikes==3)
	{
		if (X>Cab+88)
		{
			Bolted=true;
			Crawling=false;
			Posture(Person,88);
			CastChecked<ACommuter>(&Person)->Camera->SetRelativeLocation(V(9,0,72));
			Person.GetCharacterMovement()->StopMovementImmediately();
			Person.SetActorLocation(V(DoorX+Cab+98,0,90.15));
			Sound(TEXT("Slam"));
			CaptionTime=0;
		}
		return;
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
		if (X<Row-220) return;
		DangerSide=Reach[Strikes];
		Warnings[Strikes]->SetVisibility(true);
		Sound(TEXT("Latch"),.8f,.51f);
	}
	const float Prev=GrabTime;
	GrabTime+=Dt;
	const float Stretch=FMath::SmoothStep(GrabAt-.53f,GrabAt+.1f,GrabTime);
	const float Rip=FMath::SmoothStep(GrabAt+.11f,GrabAt+.82f,GrabTime);
	// The face drops below the frame before the hand reaches through.
	const float Duck=FMath::SmoothStep(.16f,.89f,GrabTime)-FMath::SmoothStep(2.4f,3.f,GrabTime);
	Pursuer->SetRelativeLocation(V(Row+177-75*Duck+260*Rip,20*DangerSide*Duck,-151*Duck));
	Claw->SetVisibility(Stretch>0);
	Claw->SetRelativeLocation(V(Row+36-246*Stretch+250*Rip,DangerSide*60,38+119*Rip));
	if (Prev<GrabAt && GrabTime>=GrabAt)
	{
		if (X<Row-238)
		{
			Warnings[Strikes]->SetVisibility(false);
			Claw->SetVisibility(false);
			GrabTime=0;
			DangerSide=0;
			return;
		}
		if (DangerSide*Local.Y>-22)
		{
			Caught++;
			Retry=1.35f;
			Pulse=1;
			Claw->SetRelativeLocation(V(X+78,Local.Y,51));
			Person.GetCharacterMovement()->StopMovementImmediately();
			Sound(TEXT("Tear"),1.f,.62f);
			return;
		}
		Sound(TEXT("Tear"),1.f,.86f+.1f*Strikes);
		Warnings[Strikes]->SetVisibility(false);
	}
	Benches[Strikes]->SetRelativeLocationAndRotation(V(Row+62*Rip,DangerSide*108*Rip,86*Rip),FRotator(-51*Rip,0,DangerSide*45*Rip));
	if (Rip>=1)
	{
		Claw->SetVisibility(false);
		DangerSide=0;
		GrabTime=0;
		Strikes++;
		if (Strikes==3)
		{
			Pursuer->SetVisibility(false);
			Barrier->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Sound(TEXT("Whisper"),.8f,.86f);
			Say(TEXT("The cab. Go!"),2.5f);
		}
		else
		{
			Pursuer->SetRelativeLocation(V(RowX(Strikes)+180,0,0));
			Barrier->SetRelativeLocation(V(RowX(Strikes)-38,0,99));
		}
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
	Headlights->SetVisibility(T>.68f);
	const float Remaining=FMath::Clamp((HitAt-T)/(HitAt-.68f),0.f,1.f);
	Headlights->SetRelativeLocation(V(Cab+485+4400*Remaining,0,0));
	if (T>=1.86f && T-DeltaSeconds<1.86f) Sound(TEXT("Horn"));
	if (T>=HitAt) Enter(EJourney::Credits);
}
