# mm. AR Data Designer · 0.1 alpha

## Français

Plugin source pour UE 5.0 à 5.9, cible UnrealEditor Win64. Un acteur MMChart affiche une série de 1 à 64 barres ou cylindres animés. Le zéro est commun, les valeurs négatives descendent et la plus grande amplitude détermine la hauteur. Chaque actualisation recalcule cette échelle. Garder les lignes dans le même ordre pour animer les mêmes catégories.

1. Copier MMARData.uplugin, Source et Config dans Plugins/MMARData du projet C++. Recompiler la cible Editor puis activer le plugin. Autre possibilité sur le poste de Marc, exécuter ./build.ps1 9 dans PowerShell pour UE 5.9 (0 à 9). La première ligne indique le dossier temporaire du paquet éditeur.
2. Depuis le dépôt, lancer la commande ci-dessous avec Python 3.9+ en adaptant le chemin du projet. Arrêter par Ctrl+C. Le connecteur écrit un fichier local réservé, remplacé toutes les deux secondes si les données changent.
3. Placer MMChart dans le niveau avec la caméra côté +X, orientée vers le centre. Régler la matière, la hauteur en cm, la vitesse, les cylindres et l’espacement. Lancer Play. Modifier et enregistrer demo.csv. L’acteur relit Saved/chart.tsv chaque seconde. Pour plusieurs séries, utiliser des sorties distinctes et modifier Fichier par acteur.

    python feed.py demo.csv "D:/MonProjet/Saved/chart.tsv"

Remplacer demo.csv par un CSV UTF-8 (label,value ou label;value), un classeur .xlsx enregistré (sheet1.xml, en-têtes puis colonnes A et B, formules déjà calculées), un fichier JSON ou une URL GET JSON sans authentification. Exemple JSON [{"label":"Paris","value":72}]. Utiliser des sources fiables, des noms courts et des nombres arrondis à deux décimales. Une erreur conserve les dernières données sans alerte à l’écran. Tester avec python test_feed.py.

Aperçu en mode Play uniquement. Pas de suivi caméra AR, de compositing ni de panneau dédié. Le test du connecteur ne valide ni le rendu ni un exécutable livré.

## English

Source plugin targeting UE 5.0 through 5.9, Win64 UnrealEditor. One MMChart actor displays a series of 1–64 animated bars or cylinders. Negative values extend below a shared baseline and the largest magnitude determines the height. Each update recalculates this scale. Keep rows in the same order to animate the same categories.

1. Copy MMARData.uplugin, Source and Config into Plugins/MMARData in a C++ project. Rebuild the Editor target and enable the plugin. Alternatively on Marc’s workstation run ./build.ps1 9 in PowerShell for UE 5.9 (0 through 9). The first line shows the temporary editor package folder.
2. From the repository run the command below with Python 3.9+ and adjust the project path. Stop with Ctrl+C. The connector replaces a dedicated local output file every two seconds if data changes.
3. Place MMChart in the level with the camera on the +X side facing the centre. Set material, height in cm, speed, cylinders and spacing. Start Play. Edit and save demo.csv. The actor reads Saved/chart.tsv every second. For multiple series use separate outputs and set File per actor.

    python feed.py demo.csv "D:/MyProject/Saved/chart.tsv"

Replace demo.csv with UTF-8 CSV (label,value or label;value), a saved .xlsx workbook (sheet1.xml, headers then columns A and B, cached formula results), a JSON file or an unauthenticated JSON GET URL. Example JSON [{"label":"Paris","value":72}]. Use trusted sources, short names and numbers rounded to two decimals. Errors retain the previous data without an on-screen warning. Test with python test_feed.py.

Play mode preview only. No AR camera tracking, compositing or custom panel. Connector tests do not validate rendering or a packaged game.

## Archives Win64 / Win64 archives

**FR** — Décompresser le ZIP correspondant à la version du moteur dans Plugins du projet fermé. Le chemin doit être Plugins/MMARData/MMARData.uplugin. Ouvrir le projet et activer le plugin. Lancer feed.py depuis Plugins/MMARData. Les archives ciblent l’éditeur Epic Win64. Les versions 5.3 à 5.6 nécessitent ici une compilation isolée des plugins tiers. Le script build.ps1 suppose une installation standard sans conflits. Pour les anciens moteurs, Compat.h fournit la macro MSVC manquante pendant la compilation.

**EN** — Extract the matching engine ZIP into the closed project’s Plugins folder. Check for Plugins/MMARData/MMARData.uplugin. Open the project and enable the plugin. Run feed.py from Plugins/MMARData. Archives target the Epic Win64 editor. Versions 5.3 through 5.6 require builds isolated from third-party plugins on this workstation. The build.ps1 script assumes a standard installation without conflicts. For older engines Compat.h supplies the missing MSVC macro during compilation.
