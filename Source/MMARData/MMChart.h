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

UCLASS()
class MMARDATA_API AMMChart : public AActor
{
    GENERATED_BODY()
public:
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
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm|Animation", meta=(DisplayName="Vitesse / Speed", ClampMin="0.1"))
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

private:
    bool SetRows(const TArray<FString>& Rows);
    virtual void BeginPlay() override;
    void Draw(float Alpha);
    void Slice(int32 Index, float Start, float End);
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
    float Countdown = 0, Progress = 1, Reveal = 1;
    bool bOn = true, bForce = true;
};
