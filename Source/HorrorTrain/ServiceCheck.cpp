#if WITH_EDITOR
#include "LastService.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "UnrealClient.h"

void RunServiceCheck(ALastService& Trip,APlayerController& Player)
{
	const FVector P=Player.GetPawn()->GetActorLocation()-FVector(Trip.DoorX,0,0);
	const float T=Trip.Elapsed;
	static TSet<FString> Frames;
	auto Frame=[&](const FString& Label)
	{
		if (Frames.Contains(Label)) return;
		Frames.Add(Label);
		UE_LOG(LogTemp,Display,TEXT("ServiceCheck: %s at %.2f %s"),*Label,Trip.Age,*P.ToString());
		FScreenshotRequest::RequestScreenshot(TEXT("Severnaya_")+Label+TEXT(".png"),false,false);
	};
	auto Key=[&](const FKey& Input, bool Down)
	{
		if (Player.IsInputKeyDown(Input)!=Down)
			Player.InputKey(FInputKeyEventArgs::CreateSimulated(Input,Down?IE_Pressed:IE_Released,Down?1.f:0.f));
	};
	bool Walk=false,Back=false,Left=false,Right=false,Use=false;
	float Yaw=90,Pitch=0;
	switch (Trip.Phase)
	{
	case EJourney::Waiting:
		if (Frames.Contains(TEXT("End")))
		{
			if (T>2) Frame(TEXT("Replay"));
			if (T>2.5f) FPlatformMisc::RequestExit(false);
			return;
		}
		if (T>3) Frame(TEXT("Start"));
		if (T>8) Frame(TEXT("Identity"));
		if (T<5) Yaw=123;
		if (T>10 && T<12) Pitch=-77;
		if (T>11) Frame(TEXT("Suit"));
		if (T>12) Yaw=22;
		if (T>13) Frame(TEXT("Station"));
		if (T>14 && T<22)
		{
			Yaw=0;
			Walk=true;
		}
		if (T>23) Frame(TEXT("DownPlatform"));
		if (T>25) Yaw=158;
		break;
	case EJourney::Passing:
		Yaw=T<2?158:T>56?30:72;
		if (T>.44f) Frame(TEXT("Arrival"));
		if (T>6) Frame(TEXT("Express"));
		if (T>59.2f) Frame(TEXT("Skid"));
		if (T>59.94f) Frame(TEXT("Stopping"));
		break;
	case EJourney::Opening:
		Yaw=30;
		if (T>.05f) Frame(TEXT("Stopped"));
		if (T>.8f) Yaw=150;
		if (T>1.f) Frame(TEXT("Tail"));
		break;
	case EJourney::Boarding:
		if (T>.3f) Frame(TEXT("Board"));
		Walk=T>1;
		break;
	case EJourney::Sealing:
		Walk=P.Y<-16;
		break;
	case EJourney::Riding:
	{
		Yaw=T<2?-78:0;
		if (T>1) Frame(TEXT("Depart"));
		if (T>3) Frame(TEXT("Car")+FString::FromInt(Trip.Car));
		if (T>2.3f) Frame(TEXT("SeatWide"));
		if (T>5.7f) Frame(TEXT("Map"));
		if (T>10.58f) Frame(TEXT("Missed"));
		if (T>12) Frame(TEXT("OffLine"));
		if (T>17) Frame(TEXT("Conductor"));
		if (T>19.45f) Frame(TEXT("ZoomOut"));
		if (T>21.6f) Frame(TEXT("Stand"));
		const float FOV=CastChecked<ACommuter>(Player.GetPawn())->Camera->FieldOfView;
		if ((T>6 && T<18 && (FOV>30 || !Trip.ViewLocked())) ||
			(T>21.6f && T<22 && (Trip.MotionLocked() || !FMath::IsNearlyEqual(FOV,Trip.NormalFOV) || FMath::Abs(P.Y)>2)))
		{
			UE_LOG(LogTemp,Error,TEXT("ServiceCheck: camera or movement at %.2f, FOV %.1f"),T,FOV);
			FPlatformMisc::RequestExit(false);
		}
		if (T<Trip.RideIntro+.5f) break;
		struct FStop { int X,Y; const TCHAR* Name; float Look=0,Pitch=0; bool Press=false; };
		static const FStop Route[]={
			{-697,0,TEXT("Rear"),180,0,true},
			{2330,0,TEXT("Locked"),0,-10,true},
			{1905,0,TEXT("Find"),112,-37,true},
			{2296,0,TEXT("Install"),-20,-18,true},
			{2340,0,TEXT("Ghost")},
			{2490,0,TEXT("Gone")},
			{2310,0,TEXT("Backtrack")},
			{4496,0,TEXT("OddSeat"),0,-14},
			{4496,84,TEXT("SideStep")},
			{4810,84,TEXT("PastSeat")},
			{4810,0,TEXT("Aisle")},
			{5492,0,TEXT("NoDoor")},
			{4718,0,TEXT("Chair"),180,-46,true},
			{4640,0,TEXT("ScrewA"),-30,37,true},
			{4640,0,TEXT("ScrewB"),30,37,true},
			{4640,0,TEXT("Vent"),0,78,true},
			{4726,78,TEXT("Roof"),0,-9},
			{5440,78,TEXT("RoofRight")},
			{5440,-76,TEXT("RoofLeft")},
			{6360,-76,TEXT("Green")},
			{6360,0,TEXT("HatchApproach")},
			{6495,0,TEXT("Hatch"),0,-48,true},
			{6495,0,TEXT("Kick"),0,-48,true},
			{6495,0,TEXT("Descend"),0,-48,true},
			{6560,0,TEXT("Pillars"),180,0},
			{5972,0,TEXT("Number"),-112,0},
			{7074,0,TEXT("Pad"),0,-15,true},
			{7650,0,TEXT("Woman"),9,-4},
			{8170,0,TEXT("Mannequin"),127,-27},
			{11930,0,TEXT("Approach")},
			{13754,0,TEXT("Cab"),0,-12,true}
		};
		static int32 Stop=0;
		static float Reached=-1;
		static float HoldUntil=-1;
		if (Trip.Keypad)
		{
			static float NextTap=T+.4f;
			static int32 Step=0;
			Frame(TEXT("Keypad"));
			if (Trip.Denied>0) { Frame(TEXT("Denied")); break; }
			if (T<NextTap) break;
			struct FTap { const TCHAR* Before; int32 Button; FKey Input=EKeys::LeftMouseButton; };
			static const FTap Taps[]={
				{TEXT(""),10},{TEXT("0"),9},{TEXT(""),4},{TEXT("5"),INDEX_NONE},
				{TEXT(""),8,EKeys::Nine},{TEXT("9"),6,EKeys::Seven},{TEXT("97"),4,EKeys::Five},{TEXT("975"),2,EKeys::Three},
				{TEXT(""),5},{TEXT("6"),0},{TEXT("61"),7},{TEXT("618"),3}
			};
			if (!Player.ShouldShowMouseCursor() || Step>=UE_ARRAY_COUNT(Taps) || Trip.Digits!=Taps[Step].Before || (Step==8 && !Frames.Contains(TEXT("Denied"))))
			{
				UE_LOG(LogTemp,Error,TEXT("ServiceCheck: keypad step %d, entry '%s'"),Step,*Trip.Digits);
				FPlatformMisc::RequestExit(false);
				break;
			}
			int32 Width,Height;
			Player.GetViewportSize(Width,Height);
			const ALastService::FKeypadLayout Layout(Width,Height);
			const FTap& Tap=Taps[Step];
			if (Tap.Button==INDEX_NONE)
			{
				Trip.TestKeypadPointer=Layout.Body().Min*.5;
				Stop--;
			}
			else if (Tap.Input==EKeys::LeftMouseButton) Trip.TestKeypadPointer=Layout.Button(Tap.Button).GetCenter();
			if (Step==4) Frame(TEXT("KeypadReopened"));
			Player.InputKey(FInputKeyEventArgs::CreateSimulated(Tap.Input,IE_Pressed,1.f));
			Player.InputKey(FInputKeyEventArgs::CreateSimulated(Tap.Input,IE_Released,0.f));
			NextTap=T+.28f;
			Step++;
			break;
		}
		Key(EKeys::Four,false);
		if (Trip.Crawling)
		{
			if (Trip.Retry>0) { Frame(TEXT("Grabbed")); break; }
			if (Trip.DangerSide!=0)
			{
				if (Trip.GrabTime>.3f) Frame(TEXT("Warning")+FString::FromInt(Trip.Strikes));
				if (Trip.GrabTime>1.2f && Trip.Caught) Frame(TEXT("Face"));
				if (Trip.GrabTime>2.2f && Trip.Caught) Frame(TEXT("Grab"));
				if (Trip.GrabTime>2.68f && Trip.Caught) Frame(TEXT("Grip"));
				if (Trip.GrabTime>3.01f && Trip.Caught) Frame(TEXT("Rip"));
				if (Trip.GrabTime>3.48f && Trip.Caught) Frame(TEXT("Toss"));
				if (Trip.Caught)
				{
					Right=Trip.DangerSide<0 && P.Y<55;
					Left=Trip.DangerSide>0 && P.Y>-55;
				}
				Walk=Trip.GrabTime<.95f;
			}
			else
			{
				Left=P.Y>10; Right=P.Y<-10;
				Walk=true;
			}
			break;
		}
		if (Trip.Bolted && Trip.ViewLocked())
		{
			if (Trip.LockTime>.82f) Frame(TEXT("Rush"));
			if (Trip.LockTime>1.26f) Frame(TEXT("Slam"));
			if (Trip.LockTime>1.87f) Frame(TEXT("Wedge"));
			if (Trip.LockTime>2.51f) Frame(TEXT("Bolt"));
			if (Trip.LockTime>3.16f) Frame(TEXT("Fists"));
			if (Trip.LockTime>3.39f) Frame(TEXT("Pound"));
			break;
		}
		if (Trip.Strikes==3 && !Trip.Bolted)
		{
			Frame(TEXT("Sprint"));
			if (P.X>Trip.Cab-300) Frame(TEXT("Pass"));
		}
		if (Trip.Bolted) Frame(TEXT("CabWide"));
		if (Trip.Screws==2 && Trip.Roof==ERoofState::Perched)
		{
			static const float Detached=T;
			Frame(TEXT("Loose"));
			if (T-Detached>.32f && T-Detached<.69f)
			{
				Pitch=-48;
				if (T-Detached>.63f) Frame(TEXT("Fallen"));
				break;
			}
		}
		if (Trip.Kicks==2 && Trip.Roof==ERoofState::Crossing)
		{
			static const float Kicked=T;
			if (T-Kicked>.24f) Frame(TEXT("Flying"));
			if (T-Kicked>.52f) Frame(TEXT("Clatter"));
		}
		if (Trip.Climbing())
		{
			Pitch=Trip.Roof==ERoofState::Ascending?38:-38;
			if (P.Z>200 && P.Z<260) Frame(Trip.Roof==ERoofState::Ascending?TEXT("Up"):TEXT("Down"));
			break;
		}
		// Keep sight of the interaction while the controller consumes the simulated key.
		if (Stop>0 && T<HoldUntil)
		{
			Yaw=Route[Stop-1].Look;
			Pitch=Route[Stop-1].Pitch;
			break;
		}
		if (Stop>=UE_ARRAY_COUNT(Route)) break;
		const FStop& Target=Route[Stop];
		const float DX=Target.X-P.X,DY=Target.Y-P.Y;
		if (FMath::Abs(DX)<24 && FMath::Abs(DY)<18)
		{
			Yaw=Target.Look;
			Pitch=Target.Pitch;
			if (Reached<0) Reached=T;
			if (T-Reached>.52f)
			{
				const FString Label=Target.Name;
				if ((Label==TEXT("Locked") && Trip.DoorHandle!=EHandleState::Missing) ||
					(Label==TEXT("Install") && Trip.DoorHandle!=EHandleState::Carried) ||
					(Label==TEXT("Backtrack") && !Trip.GhostGone) ||
					(Label==TEXT("Roof") && (Trip.Screws!=2 || Trip.Roof!=ERoofState::Crossing || P.Z>360)) ||
					(Label==TEXT("Cab") && (Trip.DoorHits!=3 || !Frames.Contains(TEXT("Sprint")) || !Trip.AtBrake || !Trip.Unlocked || !Trip.MannequinSeen || Trip.Kicks!=2 || Trip.Caught!=1 || Trip.Strikes!=3 || !Frames.Contains(TEXT("Denied")) || Trip.Roof!=ERoofState::Beyond || Trip.DoorHandle!=EHandleState::Fitted)))
				{
					UE_LOG(LogTemp,Error,TEXT("ServiceCheck: unexpected state at %s"),Target.Name);
					FPlatformMisc::RequestExit(false);
				}
				Frame(Target.Name);
				Use=Target.Press;
				if (Use) HoldUntil=T+.24f;
				Stop++;
				Reached=-1;
			}
		}
		else
		{
			Walk=DX>=24;
			Back=DX<=-24;
			Right=DY>=18;
			Left=DY<=-18;
		}
		break;
	}
	case EJourney::Braking:
		if (T>.55f) Frame(TEXT("Pull"));
		if (T>1.8f) Frame(TEXT("Far"));
		if (T>3.58f) Frame(TEXT("Fog"));
		if (T>4.7f) Frame(TEXT("Near"));
		if (T>5.07f) Frame(TEXT("Lights"));
		if (T>5.21f) Frame(TEXT("Impact"));
		if (T>5.291f) Frame(TEXT("Ram"));
		break;
	case EJourney::Credits:
		if (T>.4f) Frame(TEXT("Black"));
		if (T>6.2f) Frame(TEXT("End"));
		Key(EKeys::R,T>6.8f);
		break;
	default: break;
	}
	if (!Trip.ViewLocked()) Player.SetControlRotation(FRotator(Pitch,Yaw,0));
	Key(EKeys::Tab,Trip.Phase==EJourney::Waiting && T>7 && T<10);
	Key(EKeys::W,Walk);
	Key(EKeys::A,Left);
	Key(EKeys::D,Right);
	Key(EKeys::S,Back);
	Key(EKeys::E,Use);
	if (Trip.Age>345 || P.Z<-10)
	{
		Frame(TEXT("Failed"));
		UE_LOG(LogTemp,Error,TEXT("ServiceCheck: route did not complete"));
		FPlatformMisc::RequestExit(false);
	}
}
#endif
