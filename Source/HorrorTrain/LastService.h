#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "LastService.generated.h"

class UCameraComponent;
class UBoxComponent;
class UProceduralMeshComponent;
class UAudioComponent;
class USoundBase;
class FCarriageMesh;

UCLASS()
class ALastServiceMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	ALastServiceMode();
};

UCLASS()
class ACommuter : public ACharacter
{
	GENERATED_BODY()
public:
	ACommuter();
	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginPlay() override;
	void ShowSuit(bool Visible);
	UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
	UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Legs;
	UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Sleeves;
private:
	float Stride = 0;
	int32 LastStep = 0;
};

UCLASS()
class AServiceHUD : public AHUD
{
	GENERATED_BODY()
public:
	AServiceHUD();
	virtual void DrawHUD() override;
	UPROPERTY() TObjectPtr<UTexture2D> Cards;
};

enum class EJourney : uint8 { Waiting, Passing, Opening, Boarding, Sealing, Riding, Braking, Credits };
enum class EHandleState : uint8 { Missing, Carried, Fitted };
enum class ERoofState : uint8 { Inside, Stepping, Perched, Ascending, Crossing, Descending, Beyond };

UCLASS()
class ALastService : public AActor
{
	GENERATED_BODY()
public:
	ALastService();
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UProceduralMeshComponent> Platform;
	UPROPERTY(EditAnywhere, Category="Schedule", meta=(ClampMin="0")) float ArrivalDelay = 30;
	UPROPERTY(EditAnywhere, Category="Schedule", meta=(ClampMin="1")) float PassingDuration = 60;
	UPROPERTY(EditAnywhere, Category="Schedule", meta=(ClampMin="0")) float BoardingDelay = 1.1f;
	static constexpr int32 CarCount = 9;
	static constexpr int32 FleetSize = 9;
	static constexpr int32 Length = 1600;
	static constexpr int32 Cab = CarCount * Length - Length / 2;
	static constexpr int32 HandleSeat = Length+252;
	static constexpr int32 VentX = Length*3-160;
	static constexpr int32 Hatch = Length*4+160;
	static constexpr int32 RoofHeight = 298;
	static constexpr int32 CrawlStart = Cab-1510;
	static constexpr float LockDuration=6.85f;
	static constexpr int32 MapSeat = 3*126;
	static constexpr int32 MapSeatY = 73;
	static constexpr int32 MapX = 755, MapZ = 225;
	static constexpr float MapWidth = 116;
	static constexpr float RideIntro = 21.5f;
	static constexpr float NormalFOV = 86.f;
	static constexpr int32 CodeRows[] = {-4,-1,2,4};
	static constexpr int32 Code[] = {6,1,8,4};
	static constexpr float SkidTime = 1.55f;
	EJourney Phase = EJourney::Waiting;
	float Elapsed = 0, Age = 0, Speed = 0, Distance = 0, DoorX = 0, Pulse = 0;
	int32 Car = 0;
	FString Caption;
	float CaptionTime = 0;
	bool AtBrake = false;
	FString Prompt;
	EHandleState DoorHandle = EHandleState::Missing;
	ERoofState Roof = ERoofState::Inside;
	bool Climbing() const { return Roof==ERoofState::Ascending || Roof==ERoofState::Descending || Roof==ERoofState::Stepping; }
	bool Seated() const { return Phase==EJourney::Riding && Elapsed<RideIntro; }
	bool ViewLocked() const;
	bool MotionLocked() const;
	bool Keypad=false, Unlocked=false, MannequinSeen=false;
	FString Digits;
	int32 KeyCursor=4, Screws=0, Kicks=0;
	struct FKeypadLayout
	{
		FVector2D Center;
		float Scale;
		FKeypadLayout(float Width,float Height) : Center(Width*.5,Height*.5), Scale(FMath::Min(Width/1280,Height/720)) {}
		FBox2D Rect(float X,float Y,float Width,float Height) const
		{
			const FVector2D Mid=Center+FVector2D(X,Y)*Scale, Half=FVector2D(Width,Height)*(.5*Scale);
			return FBox2D(Mid-Half,Mid+Half);
		}
		FBox2D Body() const { return Rect(0,0,330,472); }
		FBox2D Button(int32 Index) const { return Rect((Index%3-1)*94,(Index/3)*81-79,86,72); }
	};
	FVector2D LastKeypadPointer=FVector2D::ZeroVector;
#if WITH_EDITOR
	TOptional<FVector2D> TestKeypadPointer;
#endif
	void SetKeypad(APlayerController& Player,bool Open);
	float Denied=0;
	bool GhostGone=false, Crawling=false, Bolted=false;
	int32 Strikes=0, Caught=0, DangerSide=0, DoorHits=0;
	float GrabTime=0, Retry=0, LockTime=0;
	float Blink=0;
	void Posture(ACharacter& Person, float Height);
	void Sound(const FName Name, float Gain = 1, float Pitch = 1);
	void BuildSuit(ACommuter* OwnerCharacter);
private:
	UPROPERTY() TObjectPtr<UMaterialInterface> Ink;
	UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> Drive;
	UPROPERTY() TMap<FName, TObjectPtr<USoundBase>> Sounds;
	UPROPERTY() TObjectPtr<UAudioComponent> Hum;
	UPROPERTY() TObjectPtr<UAudioComponent> Wheels;
	UPROPERTY() TObjectPtr<UAudioComponent> Wind;
	USceneComponent *Station = nullptr, *Train = nullptr, *Express = nullptr, *Tunnel = nullptr;
	UBoxComponent *Edge = nullptr, *Seal = nullptr;
	UProceduralMeshComponent *Front = nullptr, *Handle = nullptr, *Marker = nullptr, *Ghost = nullptr;
	TArray<UProceduralMeshComponent*> PassingCars, Leaves, PreviewDoors, Gates, Fasteners, Benches, Warnings;
	UProceduralMeshComponent *LooseHandle=nullptr, *FittedHandle=nullptr, *RoofLid=nullptr, *DropLid=nullptr;
	TArray<UBoxComponent*> GateBlocks;
	int32 CoachSlot = INDEX_NONE;
	float StopOffset = 0;
	float ClimbTime = 0;
	float PanelTime = -1;
	FVector ClimbFrom = FVector::ZeroVector;
	bool TriedGate=false, SawWall=false, TriedRear=false;
	UProceduralMeshComponent *VentCover=nullptr, *DollHair=nullptr, *StatusLED=nullptr;
	UProceduralMeshComponent *Pursuer=nullptr, *FaceMesh=nullptr, *Bolt=nullptr, *Headlights=nullptr;
	UProceduralMeshComponent *Upper[2]{}, *Lower[2]{}, *Hands[2]{}, *Thigh[2]{}, *Shin[2]{}, *Shoes[2]{};
	UProceduralMeshComponent *Cuffs[2]{}, *Grips[2]{};
	float ChaseTime=0, RunTime=0;
	void PoseConductor(FVector Feet,float Bend,float ReachOut,float Grip,float Lift,float Facing,float Stride);
	void LockCab(ACharacter& Person,float Dt);
	UProceduralMeshComponent *Alert=nullptr, *SpeedDisplay=nullptr;
	UBoxComponent *Barrier=nullptr;
	float TurnTime=0, HairTime=0;
	FRotator StartView;
	void UpdateMap(ACharacter& Person, float DeltaSeconds);
	void UpdateKeypad(APlayerController& Player);
	void BuildFinale();
	void UpdateFinale(ACharacter& Person, const FVector& Local, float DeltaSeconds);
	void UpdateImpact(ACharacter& Person, float DeltaSeconds);
	float GateAmount[CarCount] = {};
	int32 Furthest = -1;
	float DoorGap = 0;
	float NextFlash = 0;
	void Enter(EJourney Next);
	void Say(const FString& Text, float Seconds = 4);
	void BuildStation();
	void BuildExpress();
	void MoveExpress(float PlayerX);
	void RevealRoute();
	void BuildTrain();
	void BuildTasks();
	void UpdateTasks(const FVector& Local, float DeltaSeconds);
	void UpdateClimb(ACharacter& Person, float DeltaSeconds);
	bool GateLocked(int32 Index) const;
	void BuildCar(int32 Index);
	void BuildCab();
	void UpdateRide(const FVector& Local, float DeltaSeconds);
	USceneComponent* Group();
	UProceduralMeshComponent* Draw(USceneComponent* Parent, FCarriageMesh& Mesh, FVector Position = FVector::ZeroVector);
	UBoxComponent* Block(USceneComponent* Parent, FVector Center, FVector Size);
};
