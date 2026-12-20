#include "MMChart.h"
#include "Modules/ModuleManager.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Engine/Texture.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ProceduralMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, MMARData)

AMMChart::AMMChart()
{
    PrimaryActorTick.bCanEverTick = true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Origin")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Tube(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Mat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    Cube = Box.Object;
    Cylinder = Tube.Object;
    Base = Mat.Object;
    Palette = {FLinearColor(0.01f,0.64f,0.63f), FLinearColor(0.08f,0.24f,0.88f),
        FLinearColor(1,0.37f,0.08f), FLinearColor(0.56f,0.16f,0.85f), FLinearColor(1,0.79f,0.14f)};
}

template<class T> static T* AddPart(AActor* Owner)
{
    auto* Part = NewObject<T>(Owner, NAME_None, RF_Transient);
    Part->SetupAttachment(Owner->GetRootComponent());
    Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Part->RegisterComponent();
    return Part;
}

void AMMChart::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    if (GetWorld() && !GetWorld()->IsGameWorld()) Preview();
}

void AMMChart::Preview()
{
    bForce = true;
    if (Refresh())
    {
        Progress = Reveal = 1;
        Draw(1);
    }
}

void AMMChart::BeginPlay()
{
    Super::BeginPlay();
    bOn = bStartVisible;
    Reveal = 0;
    bForce = true;
    Refresh();
    Draw(0);
}

void AMMChart::Take() { bOn = true; }
void AMMChart::Out() { bOn = false; }

bool AMMChart::Refresh()
{
    TArray<FString> Rows;
    const FString Path = FPaths::IsRelative(FileName) ? FPaths::Combine(FPaths::ProjectSavedDir(),FileName) : FileName;
    if (bDemo) Rows = {TEXT("Paris\t72"), TEXT("Lyon\t42"), TEXT("Lille\t61"), TEXT("Nice\t28")};
    else if (!FFileHelper::LoadFileToStringArray(Rows,*Path))
    {
        Status = TEXT("Fichier indisponible / File unavailable");
        return false;
    }
    return SetRows(Rows);
}

void AMMChart::ApplyStyle()
{
    if (!Last.Num()) { Refresh(); return; }
    const FString PreviousStatus=Status;
    const TArray<FString> Cached=Last;
    bForce=true;
    if (SetRows(Cached))
    {
        Progress=1;
        Draw(1);
        Status=PreviousStatus;
    }
}

bool AMMChart::SetRows(const TArray<FString>& Rows)
{
    Status = TEXT("Données invalides / Invalid data");
    if (Rows.Num()<1 || Rows.Num()>64) return false;
    TArray<float> Next;
    TArray<FString> Names;
    const bool Radial = Style==EMMStyle::Pie || Style==EMMStyle::Ring;
    float Sum=0;
    for (const FString& Row : Rows)
    {
        FString Name, Number;
        float Value;
        if (!Row.Split(TEXT("\t"),&Name,&Number) || Name.TrimStartAndEnd().IsEmpty() || !Number.IsNumeric()
            || !LexTryParseString(Value,*Number) || !FMath::IsFinite(Value) || FMath::Abs(Value)>1.e12f) return false;
        if (Radial && Value<0) return false;
        if (!Radial && Maximum>0 && FMath::Abs(Value)>Maximum)
        {
            Status = TEXT("Hors échelle / Out of range");
            return false;
        }
        Sum += Value;
        Next.Add(Value);
        Names.Add(LabelMode==EMMLabel::NameOnly ? Name :
            LabelMode==EMMLabel::ValueOnly ? Number+Unit : Name+TEXT("  ")+Number+Unit);
    }
    if (Radial && Sum<=0) return false;
    Status = bDemo ? TEXT("Démo / Demo") : TEXT("Données valides / Valid data");
    if (!bForce && Rows==Last && Style==ActiveStyle && IsValid(Heading)) return true;
    ActiveStyle=Style;
    bForce=false;
    Last=Rows;
    if (!IsValid(Slices)) Slices=AddPart<UProceduralMeshComponent>(this);
    Slices->ClearAllMeshSections();
    if (!IsValid(Heading)) Heading=AddPart<UTextRenderComponent>(this);
    Heading->SetHorizontalAlignment(EHTA_Center);
    auto ConfigureText=[this](UTextRenderComponent* Text, const FRotator& Rotation)
    {
        Text->SetRelativeRotation(Rotation);
        Text->SetHorizSpacingAdjust(Tracking);
        Text->SetTextMaterial(TextMaterial ? TextMaterial : GetDefault<UTextRenderComponent>()->GetMaterial(0));
    };
    ConfigureText(Heading,TitleRotation);
    Heading->SetWorldSize(TitleSize>0 ? TitleSize : FontSize*1.5f);
    Heading->SetTextRenderColor(bSeparateTitleColor ? TitleColor : Ink);
    Slices->SetCastShadow(bCastShadows);
    Heading->SetText(FText::FromString(Title));
    if (Bars.Num() && !IsValid(Bars[0])) { Bars.Reset(); Links.Reset(); Labels.Reset(); }
    while (Bars.Num()<Rows.Num())
    {
        Bars.Add(AddPart<UStaticMeshComponent>(this));
        Links.Add(AddPart<UStaticMeshComponent>(this));
        Labels.Add(AddPart<UTextRenderComponent>(this));
    }
    From=Current;
    From.SetNumZeroed(Next.Num());
    Current=From;
    Values=MoveTemp(Next);
    Progress=0;
    for (int32 I=0; I<Bars.Num(); ++I)
    {
        Bars[I]->SetVisibility(false);
        Links[I]->SetVisibility(false);
        Labels[I]->SetVisibility(false);
        if (!Values.IsValidIndex(I)) continue;
        Bars[I]->SetStaticMesh(bRound ? Cylinder : Cube);
        Links[I]->SetStaticMesh(Cube);
        UMaterialInterface* Custom=Materials.IsValidIndex(I) && Materials[I] ? Materials[I] : Surface;
        UMaterialInterface* Mat=Custom ? Custom : Base;
        const bool Tint=(!Custom || bTintCustom) && Palette.Num() && !TintParameter.IsNone();
        if (Mat && (Tint || Scalars.Num() || Textures.Num()))
        {
            auto* Instance=UMaterialInstanceDynamic::Create(Mat,this);
            if (Tint) Instance->SetVectorParameterValue(TintParameter,Palette[I%Palette.Num()]);
            for (const auto& Pair : Scalars) Instance->SetScalarParameterValue(Pair.Key,Pair.Value);
            for (const auto& Pair : Textures)
                if (Pair.Value) Instance->SetTextureParameterValue(Pair.Key,Pair.Value);
            Mat=Instance;
        }
        Bars[I]->SetCastShadow(bCastShadows);
        Links[I]->SetCastShadow(bCastShadows);
        Bars[I]->SetMaterial(0,Mat);
        Links[I]->SetMaterial(0,StrokeMaterial ? StrokeMaterial : Mat);
        Slices->SetMaterial(I,Mat);
        ConfigureText(Labels[I],LabelRotation);
        Labels[I]->SetTextRenderColor(Ink);
        Labels[I]->SetHorizontalAlignment(Radial ? EHTA_Left : EHTA_Center);
        Labels[I]->SetWorldSize(FontSize);
        Labels[I]->SetText(FText::FromString(Names[I]));
    }
    Draw(0);
    return true;
}

// Extruded sectors in the YZ plane, viewed from +X.
void AMMChart::Slice(int32 Index, float Start, float End)
{
    if (End-Start<0.00001f) { Slices->ClearMeshSection(Index); return; }
    const float Trim=FMath::Min(FMath::DegreesToRadians(FMath::Max(0.f,SliceGap))*0.5f,(End-Start)*0.45f);
    Start+=Trim;
    End-=Trim;
    const float Depth=SliceDepths.IsValidIndex(Index) && SliceDepths[Index]>0 ?
        SliceDepths[Index] : (Extrusion>0 ? Extrusion : Height*0.12f);
    const float Middle=(Start+End)*0.5f;
    const FVector Offset=FVector(0,-FMath::Sin(Middle),FMath::Cos(Middle))*Explode;
    TArray<FVector> P,N;
    TArray<FVector2D> UV;
    TArray<int32> T;
    auto Quad=[&](FVector A,FVector B,FVector C,FVector D,FVector Normal)
    {
        int32 K=P.Num();
        const bool Cap=FMath::Abs(Normal.X)>0.99;
        const float Diameter=FMath::Max(0.01f,2*Height);
        for (const FVector& V : {A,B,C,D})
        {
            P.Add(V+Offset);
            if (Cap) UV.Add(FVector2D(0.5-V.Y/Diameter,0.5-V.Z/Diameter));
        }
        if (!Cap)
        {
            UV.Add(FVector2D(0,0)); UV.Add(FVector2D(1,0));
            UV.Add(FVector2D(1,1)); UV.Add(FVector2D(0,1));
        }
        for (int32 J=0;J<4;++J) N.Add(Normal);
        if (FVector::DotProduct(FVector::CrossProduct(B-A,C-A),Normal)>0)
        { T.Add(K); T.Add(K+2); T.Add(K+1); T.Add(K); T.Add(K+3); T.Add(K+2); }
        else { T.Add(K); T.Add(K+1); T.Add(K+2); T.Add(K); T.Add(K+2); T.Add(K+3); }
    };
    const float Inner=ActiveStyle==EMMStyle::Ring ? FMath::Clamp(InnerRatio,0.f,0.98f) : 0.f;
    const FVector X=FVector::ForwardVector, D=X*Depth;
    auto Ray=[](float A){return FVector(0,-FMath::Sin(A),FMath::Cos(A));};
    const int32 Count=FMath::Max(1,FMath::CeilToInt((End-Start)*FMath::Clamp(CircleSegments,12,512)/(2.f*PI)));
    for (int32 J=0;J<Count;++J)
    {
        FVector A=Ray(FMath::Lerp(Start,End,float(J)/Count))*Height;
        FVector B=Ray(FMath::Lerp(Start,End,float(J+1)/Count))*Height;
        FVector C=B*Inner, E=A*Inner;
        Quad(A,B,C,E,X);
        Quad(A-D,B-D,C-D,E-D,-X);
        Quad(A,B,B-D,A-D,(A+B).GetSafeNormal());
        if (Inner>0) Quad(E,C,C-D,E-D,-(A+B).GetSafeNormal());
        if (!J) Quad(A,E,E-D,A-D,FVector::CrossProduct(A,X).GetSafeNormal());
        if (J==Count-1) Quad(B,C,C-D,B-D,FVector::CrossProduct(X,B).GetSafeNormal());
    }
    Slices->CreateMeshSection(Index,P,T,N,UV,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
}

void AMMChart::Draw(float Alpha)
{
    if (!Values.Num() || !IsValid(Heading)) return;
    const bool Radial=ActiveStyle==EMMStyle::Pie || ActiveStyle==EMMStyle::Ring;
    const bool Side=ActiveStyle==EMMStyle::Horizontal;
    const bool Line=ActiveStyle==EMMStyle::Line;
    const float Mid=(Values.Num()-1)*0.5f;
    float Peak=Maximum, Sum=0;
    for (int32 I=0; I<Values.Num(); ++I)
    {
        Current[I]=FMath::Lerp(From[I],Values[I],Alpha);
        Peak=FMath::Max(Peak,FMath::Abs(Values[I]));
        Peak=FMath::Max(Peak,FMath::Abs(Current[I]));
        Sum+=FMath::Max(0.f,Current[I]);
    }
    const float Width=BarWidth>0 ? BarWidth : FMath::Min(50.f,Spacing*0.52f);
    const float Depth=Extrusion>0 ? Extrusion : Width;
    const float Step=LegendStep>0 ? LegendStep : FontSize*1.7f;
    const float Gap=LegendGap>0 ? LegendGap : FontSize;
    const bool WithText=LabelMode!=EMMLabel::Hidden;
    const bool Visible=Reveal>0.001f;
    Heading->SetVisibility(Visible && !Title.IsEmpty());
    Heading->SetRelativeLocation(TitleOffset+FVector(1,0,(Side ? Mid*Spacing+Width : Height)+FontSize*2.5f));
    FVector Previous=FVector::ZeroVector;
    float Angle=FMath::DegreesToRadians(StartAngle);
    for (int32 I=0;I<Values.Num();++I)
    {
        const float Position=(I-Mid)*Spacing;
        const float H=Peak>0 ? Height*Current[I]/Peak*Reveal : 0;
        auto* Bar=Bars[I];
        auto* Label=Labels[I];
        const FVector Offset=LabelOffset+(RowOffsets.IsValidIndex(I) ? RowOffsets[I] : FVector::ZeroVector);
        Label->SetVisibility(Visible && WithText);
        Bar->SetVisibility(Visible && !Radial && (Line || FMath::Abs(H)>0.001f));
        Links[I]->SetVisibility(Visible && Line && I>0);
        if (Radial)
        {
            const float End=Angle+(Sum>0 ? 2*PI*Reveal*FMath::Max(0.f,Current[I])/Sum : 0);
            Slice(I,Angle,End);
            Bar->SetVisibility(Visible && WithText);
            Bar->SetRelativeRotation(FRotator::ZeroRotator);
            Bar->SetRelativeLocation(Offset+FVector(1,-Height-Explode-Gap,(Mid-I)*Step+FontSize*0.4f));
            Bar->SetRelativeScale3D(FVector(FontSize*0.006));
            Angle=End;
            Label->SetRelativeLocation(Offset+FVector(1,-Height-Explode-Gap-FontSize,(Mid-I)*Step));
            continue;
        }
        Bar->SetRelativeRotation(Side ? FRotator(0,0,90) : FRotator::ZeroRotator);
        if (Line)
        {
            const FVector Point(0,-Position,H);
            Bar->SetRelativeLocation(Point);
            Bar->SetRelativeScale3D(FVector(PointSize*Reveal/100));
            const float Z=LabelAnchor==EMMAnchor::Base ? 0.f : LabelAnchor==EMMAnchor::Center ? H/2 : H;
            Label->SetRelativeLocation(Offset+FVector(0,-Position,Z+FontSize));
            if (I)
            {
                const FVector Diff=Point-Previous;
                Links[I]->SetRelativeLocation((Point+Previous)*0.5);
                Links[I]->SetRelativeRotation(Diff.Rotation());
                Links[I]->SetRelativeScale3D(FVector(Diff.Size()/100,LineWidth*Reveal/100,LineWidth*Reveal/100));
            }
            Previous=Point;
        }
        else
        {
            Bar->SetRelativeLocation(Side ? FVector(0,-H/2,-Position) : FVector(0,-Position,H/2));
            Bar->SetRelativeScale3D(FVector(Depth/100,Width/100,FMath::Abs(H)/100));
            FVector Anchor=Side ? FVector(0,-H/2,-Position+Width*0.6f) :
                FVector(0,-Position,H+(H<0 ? -1.5f : 0.4f)*FontSize);
            if (LabelAnchor!=EMMAnchor::Auto)
            {
                const float Along=LabelAnchor==EMMAnchor::Base ? 0.f : LabelAnchor==EMMAnchor::Center ? H/2 : H;
                Anchor=Side ? FVector(Depth/2+1,-Along,-Position-FontSize*0.4f) :
                    FVector(Depth/2+1,-Position,Along-FontSize*0.4f);
            }
            Label->SetRelativeLocation(Offset+Anchor);
        }
    }
}

void AMMChart::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Countdown-=DeltaSeconds;
    if (!bFreeze && Countdown<=0) { Refresh(); Countdown=FMath::Max(0.2f,Interval); }
    const float Target=bOn ? 1.f : 0.f;
    if (Progress>=1 && Reveal==Target) return;
    const float Step=DeltaSeconds*FMath::Max(0.1f,Speed);
    Reveal=FMath::Clamp(Reveal+(bOn ? Step : -Step),0.f,1.f);
    Progress=FMath::Min(1.f,Progress+Step);
    Draw(Progress*Progress*(3-2*Progress));
}
