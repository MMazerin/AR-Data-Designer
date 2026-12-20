#include "MMChart.h"
#include "Modules/ModuleManager.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Engine/Texture.h"
#include "Curves/CurveFloat.h"
#if WITH_EDITOR
#include "Containers/Ticker.h"
#include "EditorSupportDelegates.h"
#endif
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ProceduralMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, MMARData)

AMMChart::AMMChart()
{
    PrimaryActorTick.bCanEverTick = true;
    UpdateMotion.Ease=EMMEase::Smooth;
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
    if (GetWorld() && !GetWorld()->IsGameWorld())
    {
        Preview();
        if (bScrub) SamplePreview(ScrubPhase,MotionLength(ScrubPhase)*ScrubPercent/100.f);
    }
}

static int32 MotionRank(EMMOrder Order, int32 I, int32 Count)
{
    const int32 Edge=FMath::Min(I,Count-1-I);
    switch (Order)
    {
        case EMMOrder::Reverse: return Count-1-I;
        case EMMOrder::Center: return (Count-1)/2-Edge;
        case EMMOrder::Edges: return Edge;
        default: return I;
    }
}

float FMMTiming::Length(int32 Count) const
{
    const int32 LastRank=FMath::Max(0,Count-1);
    const bool Paired=Order==EMMOrder::Edges || Order==EMMOrder::Center;
    return FMath::Max(Delay,0.f)+FMath::Max(Duration,0.f)+FMath::Max(Stagger,0.f)*(Paired ? LastRank/2 : LastRank);
}

float FMMTiming::Sample(float Time, int32 Index, int32 Count) const
{
    const float Local=Time-FMath::Max(Delay,0.f)-FMath::Max(Stagger,0.f)*MotionRank(Order,Index,Count);
    if (Local < -0.000001f) return 0;
    if (Duration<=0 || Local>=Duration-0.000001f) return 1;
    const float T=FMath::Max(Local,0.f)/Duration;
    const float Power=FMath::Clamp(Exponent,1.f,8.f);
    switch (Ease)
    {
        case EMMEase::Smooth: return T*T*(3-2*T);
        case EMMEase::In: return FMath::Pow(T,Power);
        case EMMEase::Out: return 1-FMath::Pow(1-T,Power);
        case EMMEase::InOut: return T<0.5f ? FMath::Pow(2*T,Power)*0.5f : 1-FMath::Pow(2-2*T,Power)*0.5f;
        case EMMEase::Sine: return (1-FMath::Cos(PI*T))*0.5f;
        case EMMEase::Custom:
            if (Curve && T>0)
            {
                const float V=Curve->GetFloatValue(T);
                if (FMath::IsFinite(V)) return FMath::Clamp(V,0.f,1.f);
            }
            return T;
        default: return T;
    }
}

static TArray<float> NormalizedLevels(const TArray<float>& Data, float Maximum)
{
    float Peak=Maximum;
    for (float V : Data) Peak=FMath::Max(Peak,FMath::Abs(V));
    TArray<float> Result;
    for (float V : Data) Result.Add(Peak>0 ? V/Peak : 0.f);
    return Result;
}

float AMMChart::Rate() const { return FMath::Max(0.1f,Speed)*0.25f; }

float AMMChart::MotionLength(EMMPhase Phase) const
{
    const int32 Count=Values.Num();
    if (Phase==EMMPhase::Entry) return EntryMotion.Length(Count)/Rate();
    if (Phase==EMMPhase::Update) return UpdateMotion.Length(Count)/Rate();
    if (Phase==EMMPhase::Exit) return ExitMotion.Length(Count)/Rate();
    return (EntryMotion.Length(Count)+UpdateMotion.Length(Count)+ExitMotion.Length(Count))/Rate()
        +2*FMath::Max(0.f,PreviewHold);
}

void AMMChart::RestorePose()
{
    Current=Values;
    Levels=TargetLevels;
    Visibility.Init(1.f,Values.Num());
    bUpdating=bRevealing=false;
    Draw();
}

void AMMChart::Preview()
{
    bPreviewPlaying=bPreviewPaused=false;
    bForce=true;
    if (Refresh() || Values.Num()) RestorePose();
}

#if WITH_EDITOR
bool AMMChart::TickPreview(float DeltaSeconds)
{
    if (!bPreviewPlaying || !GetWorld() || GetWorld()->IsGameWorld() || IsActorBeingDestroyed())
    {
        bTickerRegistered=false;
        return false;
    }
    if (!bPreviewPaused)
    {
        const float Total=MotionLength(PlayingPhase);
        PreviewTime+=DeltaSeconds*FMath::Max(0.05f,PreviewRate);
        if (PreviewTime>=Total)
        {
            if (bLoopPreview && Total>0) PreviewTime=FMath::Fmod(PreviewTime,Total);
            else { PreviewTime=Total; bPreviewPlaying=false; }
        }
        SamplePreview(PlayingPhase,PreviewTime);
        FEditorSupportDelegates::RedrawAllViewports.Broadcast();
    }
    bTickerRegistered=bPreviewPlaying;
    return bTickerRegistered;
}
#endif

void AMMChart::SamplePreview(EMMPhase Phase, float Seconds)
{
    const int32 Count=Values.Num();
    if (!Count) return;
    const bool Cycle=Phase==EMMPhase::Cycle;
    float T=FMath::Clamp(Seconds,0.f,MotionLength(Phase));
    if (Cycle)
    {
        const float UpdateStart=MotionLength(EMMPhase::Entry)+FMath::Max(0.f,PreviewHold);
        const float ExitStart=UpdateStart+MotionLength(EMMPhase::Update)+FMath::Max(0.f,PreviewHold);
        if (T>=ExitStart) { Phase=EMMPhase::Exit; T-=ExitStart; }
        else if (T>=UpdateStart) { Phase=EMMPhase::Update; T-=UpdateStart; }
        else Phase=EMMPhase::Entry;
    }
    T*=Rate();
    TArray<float> Source=Values;
    if (Phase==EMMPhase::Update || (Cycle && Phase==EMMPhase::Entry))
    {
        const bool Disk=ActiveStyle==EMMStyle::Pie || ActiveStyle==EMMStyle::Ring;
        for (int32 I=0;I<Count;++I)
        {
            float V=PreviewValues.IsValidIndex(I) ? PreviewValues[I] : Values[(I+1)%Count];
            if (Count==1 && !PreviewValues.Num()) V=0;
            if (!FMath::IsFinite(V)) V=Values[I];
            if (Disk) V=FMath::Max(0.f,V);
            else if (Maximum>0) V=FMath::Clamp(V,-Maximum,Maximum);
            Source[I]=V;
        }
    }
    const TArray<float> SourceLevels=NormalizedLevels(Source,Maximum);
    for (int32 I=0;I<Count;++I)
    {
        Visibility[I]=Phase==EMMPhase::Entry ? EntryMotion.Sample(T,I,Count) :
            Phase==EMMPhase::Exit ? 1-ExitMotion.Sample(T,I,Count) : 1;
        const float A=Phase==EMMPhase::Update ? UpdateMotion.Sample(T,I,Count) : 0;
        Current[I]=FMath::Lerp(Source[I],Values[I],A);
        Levels[I]=FMath::Lerp(SourceLevels[I],TargetLevels[I],A);
    }
    Draw();
}

void AMMChart::PreviewAt(EMMPhase Phase, float Seconds)
{
    if (!GetWorld() || GetWorld()->IsGameWorld()) return;
    bPreviewPlaying=bPreviewPaused=false;
    if (!Values.Num()) Preview();
    SamplePreview(Phase,Seconds);
}

void AMMChart::StartPreview(EMMPhase Phase)
{
    if (!GetWorld() || GetWorld()->IsGameWorld()) return;
    Preview();
    PlayingPhase=Phase;
    PreviewTime=0;
    bPreviewPlaying=Values.Num()>0 && MotionLength(Phase)>0;
    SamplePreview(Phase,0);
#if WITH_EDITOR
    // A non-realtime editor viewport may never tick actors.
    if (bPreviewPlaying && !bTickerRegistered)
    {
        FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this,&AMMChart::TickPreview));
        bTickerRegistered=true;
    }
#endif
}

void AMMChart::PlayEntry() { StartPreview(EMMPhase::Entry); }
void AMMChart::PlayUpdate() { StartPreview(EMMPhase::Update); }
void AMMChart::PlayExit() { StartPreview(EMMPhase::Exit); }
void AMMChart::PlayCycle() { StartPreview(EMMPhase::Cycle); }
void AMMChart::PausePreview() { if (bPreviewPlaying) bPreviewPaused=!bPreviewPaused; }
void AMMChart::StopPreview()
{
    if (!GetWorld() || GetWorld()->IsGameWorld()) return;
    bPreviewPlaying=bPreviewPaused=false;
    RestorePose();
}

void AMMChart::BeginPlay()
{
    Super::BeginPlay();
    bPreviewPlaying=bPreviewPaused=false;
    bOn=bStartVisible;
    Visibility.Reset();
    Values.Reset();
    bForce=true;
    Refresh();
    Countdown=FMath::Max(0.2f,Interval);
}

void AMMChart::StartReveal(bool bShow)
{
    bOn=bShow;
    InitialVisibility=Visibility;
    RevealTime=0;
    bRevealing=true;
    Advance(0);
}

void AMMChart::Take() { if (!bOn) StartReveal(true); }
void AMMChart::Out() { if (bOn) StartReveal(false); }

void AMMChart::Advance(float DeltaSeconds)
{
    if ((!bRevealing && !bUpdating) || !Values.Num()) return;
    const FMMTiming& Motion=bOn ? EntryMotion : ExitMotion;
    const int32 Count=Values.Num();
    const float Step=DeltaSeconds*Rate();
    RevealTime+=Step;
    UpdateTime+=Step;
    for (int32 I=0;I<Count;++I)
    {
        if (bRevealing)
            Visibility[I]=FMath::Lerp(InitialVisibility[I],bOn ? 1.f : 0.f,Motion.Sample(RevealTime,I,Count));
        if (bUpdating)
        {
            const float A=UpdateMotion.Sample(UpdateTime,I,Count);
            Current[I]=FMath::Lerp(From[I],Values[I],A);
            Levels[I]=FMath::Lerp(StartLevels[I],TargetLevels[I],A);
        }
    }
    if (RevealTime>=Motion.Length(Count)) bRevealing=false;
    if (UpdateTime>=UpdateMotion.Length(Count)) bUpdating=false;
    Draw();
}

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
        bUpdating=false;
        Current=Values;
        Levels=TargetLevels;
        Draw();
        Status=PreviousStatus;
    }
}

bool AMMChart::SetRows(const TArray<FString>& Rows)
{
    Status = TEXT("Données invalides / Invalid data");
    if (Rows.Num()<1 || Rows.Num()>64) return false;
    TArray<float> Next;
    TArray<FString> Names, Keys;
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
        Keys.Add(Name);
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
    const int32 OldCount=Values.Num();
    From=Current;
    From.SetNumZeroed(Next.Num());
    Current=From;
    StartLevels=Levels;
    StartLevels.SetNumZeroed(Next.Num());
    Levels=StartLevels;
    Visibility.SetNumZeroed(Next.Num());
    InitialVisibility.SetNumZeroed(Next.Num());
    Values=MoveTemp(Next);
    RowNames=MoveTemp(Keys);
    TargetLabels=Names;
    TargetLevels=NormalizedLevels(Values,Maximum);
    const bool First=!OldCount;
    if (First)
    {
        Current=Values;
        Levels=TargetLevels;
        Visibility.Init(0.f,Values.Num());
    }
    else if (!bRevealing)
    {
        for (int32 I=OldCount;I<Values.Num();++I) Visibility[I]=bOn ? 1.f : 0.f;
    }
    UpdateTime=0;
    bUpdating=!First;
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
    if (First) StartReveal(bOn);
    else Advance(0);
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

void AMMChart::Draw()
{
    if (!Values.Num() || !IsValid(Heading)) return;
    const bool Radial=ActiveStyle==EMMStyle::Pie || ActiveStyle==EMMStyle::Ring;
    const bool Side=ActiveStyle==EMMStyle::Horizontal;
    const bool Line=ActiveStyle==EMMStyle::Line;
    const float Mid=(Values.Num()-1)*0.5f;
    float Sum=0;
    bool AnyVisible=false;
    for (int32 I=0; I<Values.Num(); ++I)
    {
        Sum+=FMath::Max(0.f,Current[I]);
        AnyVisible|=Visibility[I]>0.001f;
    }
    const float Width=BarWidth>0 ? BarWidth : FMath::Min(50.f,Spacing*0.52f);
    const float Depth=Extrusion>0 ? Extrusion : Width;
    const float Step=LegendStep>0 ? LegendStep : FontSize*1.7f;
    const float Gap=LegendGap>0 ? LegendGap : FontSize;
    const bool WithText=LabelMode!=EMMLabel::Hidden;
    Heading->SetVisibility(AnyVisible && !Title.IsEmpty());
    Heading->SetRelativeLocation(TitleOffset+FVector(1,0,(Side ? Mid*Spacing+Width : Height)+FontSize*2.5f));
    FVector Previous=FVector::ZeroVector;
    float Angle=FMath::DegreesToRadians(StartAngle);
    for (int32 I=0;I<Values.Num();++I)
    {
        const float Position=(I-Mid)*Spacing;
        const float Reveal=Visibility[I];
        const bool Visible=Reveal>0.001f;
        const float H=Height*Levels[I]*Reveal;
        auto* Bar=Bars[I];
        auto* Label=Labels[I];
        const FVector Offset=LabelOffset+(RowOffsets.IsValidIndex(I) ? RowOffsets[I] : FVector::ZeroVector);
        if (WithText && Visible && LabelMode!=EMMLabel::NameOnly)
        {
            const float Number=Current[I]*(bCountValues ? Reveal : 1.f);
            if ((bCountValues || (!GetWorld()->IsGameWorld() && Current[I]!=Values[I])) && Number!=Values[I])
            {
                const FString Prefix=LabelMode==EMMLabel::Both ? RowNames[I]+TEXT("  ") : FString();
                Label->SetText(FText::FromString(Prefix+FString::Printf(TEXT("%.2f"),Number)+Unit));
            }
            else Label->SetText(FText::FromString(TargetLabels[I]));
        }
        Label->SetVisibility(Visible && WithText);
        Bar->SetVisibility(Visible && !Radial && (Line || FMath::Abs(H)>0.001f));
        Links[I]->SetVisibility(Visible && Line && I>0 && Visibility[I-1]>0.001f);
        if (Radial)
        {
            const float End=Angle+(Sum>0 ? 2*PI*FMath::Max(0.f,Current[I])/Sum : 0);
            Slice(I,Angle,FMath::Lerp(Angle,End,Reveal));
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
    if (!GetWorld()->IsGameWorld()) return;
    Countdown-=DeltaSeconds;
    if (!bFreeze && Countdown<=0) { Refresh(); Countdown=FMath::Max(0.2f,Interval); }
    Advance(DeltaSeconds);
}
