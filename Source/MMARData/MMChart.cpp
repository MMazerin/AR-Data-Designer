#include "MMChart.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "UObject/ConstructorHelpers.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, MMARData)

AMMChart::AMMChart()
{
    PrimaryActorTick.bCanEverTick = true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Origin")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Tube(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    Cube = Box.Object;
    Cylinder = Tube.Object;
}

bool AMMChart::Refresh()
{
    const FString Path = FPaths::IsRelative(FileName) ? FPaths::Combine(FPaths::ProjectSavedDir(),FileName) : FileName;
    TArray<FString> Rows;
    if (!FFileHelper::LoadFileToStringArray(Rows,*Path) || Rows.Num()<1 || Rows.Num()>64) return false;
    TArray<float> Next;
    TArray<FString> Names;
    for (const FString& Row : Rows)
    {
        FString Name, Number;
        float Value;
        if (!Row.Split(TEXT("\t"),&Name,&Number) || Name.IsEmpty() || !Number.IsNumeric()
            || !LexTryParseString(Value,*Number) || !FMath::IsFinite(Value)) return false;
        Next.Add(Value);
        Names.Add(Name + TEXT("  ") + Number);
    }
    while (Bars.Num()<Rows.Num())
    {
        auto* Bar = NewObject<UStaticMeshComponent>(this);
        Bar->SetupAttachment(GetRootComponent());
        Bar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Bar->SetRelativeScale3D(FVector(0.5,0.5,0));
        Bar->RegisterComponent();
        Bars.Add(Bar);
        auto* Label = NewObject<UTextRenderComponent>(this);
        Label->SetupAttachment(GetRootComponent());
        Label->SetHorizontalAlignment(EHTA_Center);
        Label->SetWorldSize(12);
        Label->SetTextRenderColor(FColor(45,220,245));
        Label->RegisterComponent();
        Labels.Add(Label);
    }
    Values = MoveTemp(Next);
    for (int32 I=0; I<Bars.Num(); ++I)
    {
        const bool Active = Values.IsValidIndex(I);
        Bars[I]->SetVisibility(Active);
        Labels[I]->SetVisibility(Active);
        if (!Active) continue;
        Bars[I]->SetStaticMesh(bRound ? Cylinder : Cube);
        Bars[I]->SetMaterial(0,Surface);
        Labels[I]->SetText(FText::FromString(Names[I]));
    }
    return true;
}

void AMMChart::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Countdown -= DeltaSeconds;
    if (Countdown<=0) { Refresh(); Countdown=1; }
    float Peak=0;
    for (float V : Values) Peak=FMath::Max(Peak,FMath::Abs(V));
    for (int32 I=0; I<Values.Num(); ++I)
    {
        const float Goal = Peak>0 ? Values[I]/Peak*Height : 0;
        const float Z = FMath::FInterpTo(float(Bars[I]->GetRelativeLocation().Z),Goal*0.5f,DeltaSeconds,Speed);
        const float Y = (I-(Values.Num()-1)*0.5f)*Spacing;
        Bars[I]->SetRelativeLocation(FVector(0,Y,Z));
        Bars[I]->SetRelativeScale3D(FVector(0.5,0.5,FMath::Abs(Z)*0.02));
        Labels[I]->SetRelativeLocation(FVector(0,Y,Z*2+(Z<0?-20:6)));
    }
}
