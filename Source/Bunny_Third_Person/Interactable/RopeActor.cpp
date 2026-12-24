#include "Interactable/RopeActor.h"

ARopeActor::ARopeActor()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* AnchorComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RopeAnchor"));
	RootComponent = AnchorComponent;

	RopeMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("RopeMesh"));
	RopeMesh->SetupAttachment(RootComponent);

	RopeMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	RopeMesh->SetCollisionObjectType(ECC_PhysicsBody);
	RopeMesh->SetCollisionResponseToAllChannels(ECR_Block);
	RopeMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	RopeMesh->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	RopeMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void ARopeActor::BeginPlay()
{
	Super::BeginPlay();

	if (!RopeMesh) return;

	if (RopeMesh->GetBoneIndex(PhysicsStartBone) == INDEX_NONE)
	{
		UE_LOG(LogTemp, Error, TEXT("ARopeActor '%s': PhysicsStartBone '%s' does not exist on RopeMesh!"),
			*GetName(), *PhysicsStartBone.ToString());
		return;
	}

	// Simulate the bone order top to bottom
	SimulatedBones.Reset();
	const int32 NumBones = RopeMesh->GetNumBones();
	for (int32 i = 0; i < NumBones; ++i) {
		const FName BoneName = RopeMesh->GetBoneName(i);
		if (RopeMesh->IsSimulatingPhysics(BoneName) &&
			(BoneName == PhysicsStartBone || RopeMesh->BoneIsChildOf(BoneName, PhysicsStartBone)))
		{
			SimulatedBones.Add(BoneName);
		}
	}
}

FName ARopeActor::GetClosestSimulatedBone(const FVector& WorldLocation) const
{
	if (!RopeMesh) return NAME_None;

	FName ClosestBone = PhysicsStartBone;
	float BestDistSq = TNumericLimits<float>::Max();

	if (SimulatedBones.Num() > 0)
	{
		for (const FName& BoneName : SimulatedBones) {
			const float DistSq = FVector::DistSquared(WorldLocation, RopeMesh->GetSocketLocation(BoneName));
			if (DistSq < BestDistSq) {
				BestDistSq = DistSq;
				ClosestBone = BoneName;
			}
		}
		return ClosestBone;
	}

	const int32 NumBones = RopeMesh->GetNumBones();
	for (int32 i = 0; i < NumBones; ++i)
	{
		const FName BoneName = RopeMesh->GetBoneName(i);
		if (RopeMesh->IsSimulatingPhysics(BoneName))
		{
			const float DistSq = FVector::DistSquared(WorldLocation, RopeMesh->GetSocketLocation(BoneName));
			if (DistSq < BestDistSq)
			{
				BestDistSq = DistSq;
				ClosestBone = BoneName;
			}
		}
	}

	return ClosestBone;
}

FVector ARopeActor::GetAnchorLocation() const
{
	return RopeMesh ? RopeMesh->GetSocketLocation(PhysicsStartBone) : GetActorLocation();
}