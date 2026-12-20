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

private:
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
