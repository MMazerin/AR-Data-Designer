#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MMChart.generated.h"

UCLASS()
class MMARDATA_API AMMChart : public AActor
{
    GENERATED_BODY()
public:
    AMMChart();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Fichier / File"))
    FString FileName = TEXT("chart.tsv");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Hauteur / Height"))
    float Height = 180;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Espacement / Spacing"))
    float Spacing = 100;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Vitesse / Speed"))
    float Speed = 4;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Cylindres / Cylinders"))
    bool bRound = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="mm", meta=(DisplayName="Matière / Material"))
    UMaterialInterface* Surface = nullptr;
    UFUNCTION(BlueprintCallable, Category="mm", meta=(DisplayName="Actualiser / Refresh"))
    bool Refresh();
private:
    UPROPERTY()
    UStaticMesh* Cube;
    UPROPERTY()
    UStaticMesh* Cylinder;
    UPROPERTY()
    TArray<UStaticMeshComponent*> Bars;
    UPROPERTY()
    TArray<class UTextRenderComponent*> Labels;
    TArray<float> Values;
    float Countdown = 0;
};
