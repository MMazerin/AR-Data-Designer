#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MMChart.generated.h"

UENUM(BlueprintType)
enum class EMMStyle : uint8
{
    Bars UMETA(DisplayName="Colonnes / Columns"),
    Horizontal UMETA(DisplayName="Classement / Horizontal bars"),
    Line UMETA(DisplayName="Courbe / Line"),
    Pie UMETA(DisplayName="Camembert / Pie"),
    Ring UMETA(DisplayName="Anneau / Ring")
};

class UTexture;

UENUM(BlueprintType)
enum class EMMLabel : uint8
{
    Both UMETA(DisplayName="Nom et valeur / Name and value"),
    NameOnly UMETA(DisplayName="Nom / Name"),
    ValueOnly UMETA(DisplayName="Valeur / Value"),
    Hidden UMETA(DisplayName="Masqué / Hidden")
};

UENUM(BlueprintType)
enum class EMMAnchor : uint8
{
    Auto UMETA(DisplayName="Automatique / Automatic"),
    Base UMETA(DisplayName="Base / Baseline"),
    Center UMETA(DisplayName="Centre / Center"),
    End UMETA(DisplayName="Extrémité / Tip")
};

UENUM(BlueprintType)
enum class EMMEase : uint8
{
    Linear UMETA(DisplayName="Linéaire / Linear"),
    Smooth UMETA(DisplayName="Progressive / Smooth"),
    In UMETA(DisplayName="Accélération / Ease in"),
    Out UMETA(DisplayName="Décélération / Ease out"),
    InOut UMETA(DisplayName="Accélération et freinage / Ease in-out"),
    Sine UMETA(DisplayName="Sinusoïdale / Sine"),
    Custom UMETA(DisplayName="Courbe personnalisée / Custom curve")
};

UENUM(BlueprintType)
enum class EMMOrder : uint8
{
    Forward UMETA(DisplayName="Dans l’ordre / Forward"),
    Reverse UMETA(DisplayName="Ordre inverse / Reverse"),
    Center UMETA(DisplayName="Depuis le centre / Center out"),
    Edges UMETA(DisplayName="Depuis les bords / Edges in")
};

UENUM(BlueprintType)
enum class EMMPhase : uint8
{
    Entry UMETA(DisplayName="Entrée / Entry"),
    Update UMETA(DisplayName="Mise à jour / Update"),
    Exit UMETA(DisplayName="Sortie / Exit"),
    Cycle UMETA(DisplayName="Cycle complet / Full cycle")
};

USTRUCT(BlueprintType)
struct MMARDATA_API FMMTiming
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Durée par élément / Duration per item (s)", ClampMin="0"))
    float Duration = 0.25f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Attente initiale / Start delay (s)", ClampMin="0"))
    float Delay = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Décalage / Stagger (s)", ClampMin="0"))
    float Stagger = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Ordre / Order"))
    EMMOrder Order = EMMOrder::Forward;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Accélération / Easing"))
    EMMEase Ease = EMMEase::Linear;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Exposant / Exponent", ClampMin="1", ClampMax="8"))
    float Exponent = 3;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Courbe normalisée / Normalized curve"))
    class UCurveFloat* Curve = nullptr;

    float Length(int32 Count) const;
    float Sample(float Time, int32 Index, int32 Count) const;
};

UENUM(BlueprintType)
enum class EMMEffect : uint8
{
    Cut UMETA(DisplayName="Coupe / Cut"),
    Move UMETA(DisplayName="Translation / Translate"),
    Turn UMETA(DisplayName="Rotation / Rotate"),
    Scale UMETA(DisplayName="Échelle / Scale"),
    Fade UMETA(DisplayName="Fondu / Fade"),
    Mix UMETA(DisplayName="Combinaison / Combine")
};

USTRUCT(BlueprintType)
struct MMARDATA_API FMMEffectSettings
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Effet / Effect"))
    EMMEffect Effect = EMMEffect::Cut;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Translation locale / Local translation (cm)"))
    FVector Translation = FVector(0,0,-30);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Rotation / Rotation (°)"))
    FRotator Rotation = FRotator(0,0,45);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Échelle relative / Relative scale"))
    FVector Scale = FVector(0.1);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Opacité minimale / Minimum opacity", ClampMin="0", ClampMax="1"))
    float Opacity = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Temps indépendants / Override timing"))
    bool bOverrideTiming = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Temps de piste / Track timing", EditCondition="bOverrideTiming"))
    FMMTiming Timing;

    bool Fades() const { return Effect==EMMEffect::Fade || Effect==EMMEffect::Mix; }
};

USTRUCT(BlueprintType)
struct MMARDATA_API FMMTrack
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Entrée / Entry"))
    FMMEffectSettings Entry;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Mise à jour / Update"))
    FMMEffectSettings Update;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Sortie / Exit"))
    FMMEffectSettings Exit;

    bool Fades() const { return Entry.Fades() || Update.Fades() || Exit.Fades(); }
};

// X and Y are complementary entry/exit contributions. Z drives the update pulse.
struct FMMTrackState
{
    FVector Weights=FVector::ZeroVector;
    FVector Origin=FVector::ZeroVector;
    float Shown() const { return FMath::Clamp(float(1-Weights.X-Weights.Y),0.f,1.f); }
};

struct FMMPose
{
    FVector Offset=FVector::ZeroVector;
    FVector Scale=FVector::OneVector;
    FRotator Rotation=FRotator::ZeroRotator;
    float Alpha=1;
    void Apply(USceneComponent* Part) const;
};

USTRUCT(BlueprintType)
struct MMARDATA_API FMMTypeStyle
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Police / Font"))
    class UFont* Typeface = nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Profondeur (cm) / Depth (cm)",ClampMin="0"))
    float Depth = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Biseau (cm) / Bevel (cm)",ClampMin="0"))
    float Bevel = 0;
};

UCLASS()
class MMARDATA_API AMMChart : public AActor
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Typographie / Typography", meta=(DisplayName="Police commune / Shared font"))
    class UFont* SharedFont = nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Typographie / Typography", meta=(DisplayName="Titre / Title"))
    FMMTypeStyle TitleType;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Typographie / Typography", meta=(DisplayName="Libellés / Labels"))
    FMMTypeStyle LabelType;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Typographie / Typography", meta=(DisplayName="Valeurs / Values"))
    FMMTypeStyle ValueType;
    AMMChart();
    virtual void Tick(float DeltaSeconds) override;
    virtual void OnConstruction(const FTransform& Transform) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Graphique / Chart"))
    EMMStyle Style = EMMStyle::Bars;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Titre / Title"))
    FString Title;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Unité / Unit"))
    FString Unit;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Taille / Size", ClampMin="1"))
    float Height = 180;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Espacement / Spacing", ClampMin="1"))
    float Spacing = 100;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Cylindres / Cylinders"))
    bool bRound = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Matière / Material"))
    UMaterialInterface* Surface = nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Texte / Text"))
    FColor Ink = FColor::White;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Couleurs / Colors"))
    TArray<FLinearColor> Palette;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Corps / Text size", ClampMin="1"))
    float FontSize = 14;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Design", meta=(DisplayName="Échelle fixe / Fixed maximum", ClampMin="0"))
    float Maximum = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Data", meta=(DisplayName="Fichier / File"))
    FString FileName = TEXT("chart.tsv");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Data", meta=(DisplayName="Gel / Freeze"))
    bool bFreeze = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Data", meta=(DisplayName="Intervalle / Interval (s)", ClampMin="0.2"))
    float Interval = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Data", meta=(DisplayName="Démonstration / Demo"))
    bool bDemo = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category="mm|Data", meta=(DisplayName="État / Status"))
    FString Status;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Animation", meta=(DisplayName="Vitesse globale / Global speed (4 = 1×)", ClampMin="0.1"))
    float Speed = 4;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Animation", meta=(DisplayName="Visible au départ / Start visible"))
    bool bStartVisible = true;

    UFUNCTION(BlueprintCallable, Category="mm", meta=(DisplayName="Actualiser / Refresh"))
    bool Refresh();
    UFUNCTION(CallInEditor, BlueprintCallable, Category="mm", meta=(DisplayName="Aperçu / Preview"))
    void Preview();
    UFUNCTION(BlueprintCallable, Category="mm", meta=(DisplayName="Afficher / Take"))
    void Take();
    UFUNCTION(BlueprintCallable, Category="mm", meta=(DisplayName="Masquer / Out"))
    void Out();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Volumes", meta=(DisplayName="Largeur des barres / Bar width (cm, 0 auto)", ClampMin="0"))
    float BarWidth = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Volumes", meta=(DisplayName="Profondeur / Depth (cm, 0 auto)", ClampMin="0"))
    float Extrusion = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Volumes", meta=(DisplayName="Taille des points / Marker size (cm)", ClampMin="0"))
    float PointSize = 11.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Volumes", meta=(DisplayName="Épaisseur du trait / Stroke width (cm)", ClampMin="0"))
    float LineWidth = 3.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Volumes", meta=(DisplayName="Ombres portées / Cast shadows"))
    bool bCastShadows = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Disques et anneaux / Radial", meta=(DisplayName="Rayon intérieur / Inner radius ratio", ClampMin="0", ClampMax="0.98"))
    float InnerRatio = 0.58f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Disques et anneaux / Radial", meta=(DisplayName="Angle initial / Start angle (°)", ClampMin="-360", ClampMax="360"))
    float StartAngle = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Disques et anneaux / Radial", meta=(DisplayName="Jour entre secteurs / Sector gap (°)", ClampMin="0", ClampMax="90"))
    float SliceGap = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Disques et anneaux / Radial", meta=(DisplayName="Écartement radial / Explode (cm)", ClampMin="0"))
    float Explode = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Disques et anneaux / Radial", meta=(DisplayName="Profondeurs par secteur / Per-slice depths (cm)"))
    TArray<float> SliceDepths;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Disques et anneaux / Radial", meta=(DisplayName="Interligne de légende / Legend spacing (cm, 0 auto)", ClampMin="0"))
    float LegendStep = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Disques et anneaux / Radial", meta=(DisplayName="Marge de légende / Legend gap (cm, 0 auto)", ClampMin="0"))
    float LegendGap = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Disques et anneaux / Radial", meta=(DisplayName="Résolution du cercle / Circle segments", ClampMin="12", ClampMax="512"))
    int32 CircleSegments = 126;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Shaders", meta=(DisplayName="Matières par ligne / Per-row materials"))
    TArray<UMaterialInterface*> Materials;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Shaders", meta=(DisplayName="Matière du trait / Stroke material"))
    UMaterialInterface* StrokeMaterial = nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Shaders", meta=(DisplayName="Appliquer la palette aux matières / Tint custom materials"))
    bool bTintCustom = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Shaders", meta=(DisplayName="Paramètre de couleur / Color parameter"))
    FName TintParameter = TEXT("Color");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Shaders", meta=(DisplayName="Paramètres scalaires / Scalar parameters"))
    TMap<FName, float> Scalars;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Shaders", meta=(DisplayName="Textures par paramètre / Texture parameters"))
    TMap<FName, UTexture*> Textures;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Shaders", meta=(DisplayName="Matière des textes / Text material"))
    UMaterialInterface* TextMaterial = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Contenu / Content"))
    EMMLabel LabelMode = EMMLabel::Both;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Ancrage / Anchor"))
    EMMAnchor LabelAnchor = EMMAnchor::Auto;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Décalage des libellés / Label offset"))
    FVector LabelOffset = FVector::ZeroVector;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Rotation des libellés / Label rotation"))
    FRotator LabelRotation = FRotator::ZeroRotator;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Décalages par ligne / Per-row offsets"))
    TArray<FVector> RowOffsets;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Décalage du titre / Title offset"))
    FVector TitleOffset = FVector::ZeroVector;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Rotation du titre / Title rotation"))
    FRotator TitleRotation = FRotator::ZeroRotator;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Corps du titre / Title size (0 auto)", ClampMin="0"))
    float TitleSize = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Couleur du titre indépendante / Separate title color"))
    bool bSeparateTitleColor = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Couleur du titre / Title color"))
    FColor TitleColor = FColor::White;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Textes / Text", meta=(DisplayName="Approche / Letter spacing", ClampMin="-10", ClampMax="100"))
    float Tracking = 0;

    UFUNCTION(BlueprintCallable, Category="mm", meta=(DisplayName="Appliquer le style / Apply style"))
    void ApplyStyle();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Animation", meta=(DisplayName="Entrée / Entry"))
    FMMTiming EntryMotion;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Animation", meta=(DisplayName="Mise à jour / Update"))
    FMMTiming UpdateMotion;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Animation", meta=(DisplayName="Sortie / Exit"))
    FMMTiming ExitMotion;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Animation", meta=(DisplayName="Compteur animé / Animate numbers"))
    bool bCountValues = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Pistes indépendantes / Independent tracks"))
    bool bIndependentTracks = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Objets 3D / 3D objects", EditCondition="bIndependentTracks"))
    FMMTrack BodyTrack;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Libellés / Labels", EditCondition="bIndependentTracks"))
    FMMTrack NameTrack;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Valeurs / Values", EditCondition="bIndependentTracks"))
    FMMTrack NumberTrack;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Titre / Title", EditCondition="bIndependentTracks"))
    FMMTrack TitleTrack;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Décalage des valeurs / Value offset", EditCondition="bIndependentTracks"))
    FVector NumberOffset = FVector::ZeroVector;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Corps des valeurs / Value size (0 auto)", ClampMin="0", EditCondition="bIndependentTracks"))
    float NumberSize = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Couleur des valeurs / Value color", EditCondition="bIndependentTracks"))
    FColor NumberColor = FColor::White;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Fondu avec la matière personnalisée / Fade with custom material", EditCondition="bIndependentTracks"))
    bool bCustomOpacity = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Pistes / Tracks", meta=(DisplayName="Paramètre d’opacité / Opacity parameter", EditCondition="bCustomOpacity"))
    FName OpacityParameter = TEXT("Opacity");

    UPROPERTY(EditAnywhere, Category="mm|Aperçu / Preview", meta=(DisplayName="Boucle / Loop"))
    bool bLoopPreview = false;
    UPROPERTY(EditAnywhere, Category="mm|Aperçu / Preview", meta=(DisplayName="Temps de lecture du graphique / Hold (s)", ClampMin="0"))
    float PreviewHold = 1;
    UPROPERTY(EditAnywhere, Category="mm|Aperçu / Preview", meta=(DisplayName="Ralenti / Playback rate", ClampMin="0.05", ClampMax="4"))
    float PreviewRate = 1;
    UPROPERTY(EditAnywhere, Category="mm|Aperçu / Preview", meta=(DisplayName="Valeurs de départ / Preview start values"))
    TArray<float> PreviewValues;
    UPROPERTY(EditAnywhere, Category="mm|Aperçu / Preview", meta=(DisplayName="Phase à examiner / Scrub phase"))
    EMMPhase ScrubPhase = EMMPhase::Cycle;
    UPROPERTY(EditAnywhere, Category="mm|Aperçu / Preview", meta=(DisplayName="Position manuelle / Manual scrub"))
    bool bScrub = false;
    UPROPERTY(EditAnywhere, Category="mm|Aperçu / Preview", meta=(DisplayName="Position (%) / Position (%)", ClampMin="0", ClampMax="100"))
    float ScrubPercent = 0;
    UFUNCTION(CallInEditor, BlueprintCallable, Category="mm|Aperçu / Preview", meta=(DisplayName="Entrée / Entry"))
    void PlayEntry();
    UFUNCTION(CallInEditor, BlueprintCallable, Category="mm|Aperçu / Preview", meta=(DisplayName="Mise à jour / Update"))
    void PlayUpdate();
    UFUNCTION(CallInEditor, BlueprintCallable, Category="mm|Aperçu / Preview", meta=(DisplayName="Sortie / Exit"))
    void PlayExit();
    UFUNCTION(CallInEditor, BlueprintCallable, Category="mm|Aperçu / Preview", meta=(DisplayName="Cycle complet / Full cycle"))
    void PlayCycle();
    UFUNCTION(CallInEditor, BlueprintCallable, Category="mm|Aperçu / Preview", meta=(DisplayName="Pause ou reprise / Pause or resume"))
    void PausePreview();
    UFUNCTION(CallInEditor, BlueprintCallable, Category="mm|Aperçu / Preview", meta=(DisplayName="Arrêter et restaurer / Stop and restore"))
    void StopPreview();
    UFUNCTION(BlueprintCallable, Category="mm|Animation", meta=(DisplayName="Examiner un instant / Sample preview"))
    void PreviewAt(EMMPhase Phase, float Seconds);
    UFUNCTION(BlueprintPure, Category="mm|Animation", meta=(DisplayName="Durée totale / Total duration"))
    float MotionLength(EMMPhase Phase) const;
private:
    void SyncType(int32 Slot, class UTextRenderComponent* Flat, const FMMTypeStyle& Style, bool bFade);
    UPROPERTY(Transient)
    TArray<class UText3DComponent*> Glyphs;
    UPROPERTY(Transient)
    TArray<class UMaterialInstanceDynamic*> GlyphMaterials;
#if WITH_EDITOR
    bool TickPreview(float DeltaSeconds);
    bool bTickerRegistered=false;
#endif
    const FMMTiming& TimingFor(const FMMTrack& Track, EMMPhase Phase) const;
    void SampleTracks(int32 I, EMMPhase Phase, float Time, bool bPreview);
    FMMPose PoseFor(int32 Layer, int32 I) const;
    void DrawTracks(int32 I, const FMMPose& BodyPose);
    TArray<FMMTrackState> Layers[4];
    TArray<float> Counter, CounterStart;
    TArray<FString> RawNumbers;
    UPROPERTY(Transient)
    TArray<class UTextRenderComponent*> Numbers;
    UPROPERTY()
    UMaterialInterface* FadeText;
    UPROPERTY()
    UMaterialInterface* FadeBody;
    void StartPreview(EMMPhase Phase);
    void SamplePreview(EMMPhase Phase, float Seconds);
    void RestorePose();
    void StartReveal(bool bShow);
    void Advance(float DeltaSeconds);
    float Rate() const;
    TArray<float> Visibility, InitialVisibility, Levels, StartLevels, TargetLevels;
    TArray<FString> RowNames, TargetLabels;
    float RevealTime=0, UpdateTime=0, PreviewTime=0;
    EMMPhase PlayingPhase=EMMPhase::Cycle;
    bool bPreviewPlaying=false, bPreviewPaused=false, bRevealing=false, bUpdating=false;

    bool SetRows(const TArray<FString>& Rows);
    virtual void BeginPlay() override;
    void Draw();
    void Slice(int32 Index, float Start, float End, const FMMPose& Pose);
    UPROPERTY()
    UStaticMesh* Cube;
    UPROPERTY()
    UStaticMesh* Cylinder;
    UPROPERTY()
    UMaterialInterface* Base;
    UPROPERTY(Transient)
    TArray<UStaticMeshComponent*> Bars;
    UPROPERTY(Transient)
    TArray<UStaticMeshComponent*> Links;
    UPROPERTY(Transient)
    TArray<class UTextRenderComponent*> Labels;
    UPROPERTY(Transient)
    class UProceduralMeshComponent* Slices;
    UPROPERTY(Transient)
    class UTextRenderComponent* Heading;
    TArray<float> Values, From, Current;
    EMMStyle ActiveStyle = EMMStyle::Bars;
    TArray<FString> Last;
    float Countdown = 0;
    bool bOn = true, bForce = true;
};
