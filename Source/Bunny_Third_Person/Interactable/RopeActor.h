// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RopeActor.generated.h"

UCLASS()
class BUNNY_THIRD_PERSON_API ARopeActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARopeActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rope")
	USkeletalMeshComponent* RopeMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Rope")
	FName PhysicsStartBone = TEXT("CableSegment_005");

	/** Finds the closest bone that is actually simulating physics */
	UFUNCTION(BlueprintCallable, Category = "Rope")
	FName GetClosestSimulatedBone(const FVector& WorldLocation) const;

	/** Returns the world location of the rope's fixed anchor */
	UFUNCTION(BlueprintPure, Category = "Rope")
	FVector GetAnchorLocation() const;

	/** Return the ordered chain of physics bones from top to botton **/
	UFUNCTION(BlueprintPure, Category = "Rope")
	const TArray<FName>& GetSimulatedBones() const { return SimulatedBones; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Rope")
	TArray<FName> SimulatedBones;
};