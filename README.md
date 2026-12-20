# mm. AR Data Designer · 0.2.0 alpha

[Français](#français) · [English](#english) · [ZIP Win64](https://github.com/MMazerin/AR-Data-Designer/releases/tag/v0.2.0-alpha)

| Colonnes · Columns | Classement · Horizontal bars |
| --- | --- |
| ![Colonnes / Columns](BARS.png) | ![Classement / Horizontal bars](HORIZONTAL.png) |
| **Courbe · Line** | **Anneau · Ring** |
| ![Courbe / Line](LINE.png) | ![Anneau / Ring](RING.png) |

[Camembert · Pie](PIE.png) · Unreal Engine 5.6 · 960 × 540

## Français

Créez un graphique 3D dans Unreal Editor et faites évoluer ses valeurs depuis un tableur, un fichier, une API ou le panneau local Designer. Aucun compte en ligne requis pour utiliser le plugin.

### Première scène

1. Fermez le projet. Décompressez l’archive de votre version UE dans son dossier Plugins. Vérifiez le chemin Plugins/MMARData/MMARData.uplugin. Pour une mise à niveau, conservez vos données et remplacez le dossier complet de l’ancienne version.
2. Activez **mm. AR Data Designer** et **Procedural Mesh Component**. Redémarrez. Placez **MMChart** dans un niveau éclairé. Placez la caméra du côté +X, orientée vers −X. Dans Détails, cochez **Démonstration** puis **Aperçu**.
3. Choisissez colonnes, classement horizontal, courbe, camembert ou anneau. Le bouton Cylindres modifie la forme des colonnes et barres. Ajustez titre, unité, corps, palette, hauteur et espacement en fonction du cadre. Une matière personnalisée remplace la palette. Laissez de la place à droite pour la légende circulaire.
4. Décochez Démonstration. Fournissez le fichier Saved/chart.tsv par une des deux méthodes ci-dessous. Cliquez sur Aperçu pour relire dans l’éditeur. Lancez Play pour les mises à jour automatiques. Fichier accepte un chemin absolu ou relatif au dossier Saved. Utilisez un fichier par série.

### Panneau local

![Édition des données dans Designer](designer.png)

Ouvrez **Designer.html** directement dans Chrome ou Edge. Saisissez les chiffres ou importez un CSV, TSV ou JSON. Triez, vérifiez l’aperçu 2D et enregistrez chart.tsv dans Saved. Les sauvegardes suivantes ciblent le même fichier jusqu’au rechargement de la page. Si le navigateur télécharge le fichier, copiez-le dans Saved. Le panneau ne transmet que les noms et valeurs. Réglez le style dans Unreal. Ne lancez pas simultanément le connecteur sur la même sortie.

### Connecteur Python 3.9 ou plus récent

Depuis le dossier du plugin, lancez une commande à la fois. Ctrl+C arrête la boucle. Aucun module externe requis. Sous Windows, remplacez python feed.py par .\Connect.ps1 pour utiliser Python fourni avec Unreal. Définissez MMAR_ENGINE si le dossier Engine est hors des chemins usuels.

    python feed.py demo.csv "D:/Projet/Saved/chart.tsv"
    python feed.py scores.xlsx "D:/Projet/Saved/chart.tsv" --label Ville --value Score --sheet 1
    python feed.py resultats.json "D:/Projet/Saved/chart.tsv" --root data.rows --label city --value stats.total --once
    python feed.py https://example.org/data "D:/Projet/Saved/chart.tsv" --interval 5

CSV UTF-8 séparé par virgules ou points-virgules, avec en-têtes label et value. JSON de type [{"label":"Paris","value":72}]. Pour Excel, enregistrez un .xlsx avec les en-têtes en première ligne et les résultats des formules déjà calculés. Par défaut, le connecteur prend les colonnes A et B si les en-têtes standard manquent. Le numéro de feuille correspond à sheetN.xml dans le classeur. Les options de correspondance concernent le connecteur.

API GET JSON limitée à 4 Mo et cinq secondes par requête. Si MMAR_TOKEN existe dans l’environnement, le connecteur l’envoie comme jeton Bearer exclusivement en HTTPS, sans redirection. Utilisez uniquement des sources et des destinations de confiance. Le connecteur remplace le TSV de manière atomique, toutes les deux secondes par défaut, uniquement en cas de changement. Une erreur conserve les dernières données. Surveillez aussi la console du connecteur, car Unreal ne détecte pas une source amont interrompue tant que le TSV reste lisible.

### Régie et limites

- Une série de 1 à 64 lignes. Conservez l’ordre pour animer les mêmes catégories. Les graphiques circulaires exigent des valeurs positives ou nulles avec un total strictement positif. Les autres acceptent les négatifs. Maximum à zéro active l’échelle automatique. Un dépassement de l’échelle fixe est refusé.
- Dans Blueprint, utilisez Take, Out, Refresh et Freeze. Freeze suspend la lecture automatique. Visible au départ règle l’entrée. Vitesse 4 donne une transition de 0,25 s, soit environ 6 images à 25 i/s. Les libellés prennent immédiatement la valeur cible.
- L’aperçu en éditeur utilise des composants temporaires. Après réouverture d’une carte, cliquez sur Aperçu si nécessaire. Pour l’antenne, contrôlez les accents, les noms longs, le contraste et le cadrage avec votre caméra. Aucun suivi de caméra, détourage, compositing ou jeu empaqueté validé.
- Les sources sont incluses. build.ps1 utilise E:/Epic Games et crée un paquet éditeur temporaire. Des plugins tiers du poste peuvent empêcher cette commande. Les ZIP publiés ont été produits avec des compilations isolées quand nécessaire. Testez le connecteur avec python test_feed.py. Le dépôt inclut test_ui.cjs (Playwright et Chrome) et smoke.py pour un hôte Unreal temporaire avec Python activé.

## English

Create a 3D chart in Unreal Editor and update its values from a spreadsheet, file, API or the local Designer panel. No online account is required to use the plugin.

### First scene

1. Close the project. Extract the archive matching your UE version into its Plugins folder. Check for Plugins/MMARData/MMARData.uplugin. When upgrading, preserve your data and replace the entire previous plugin folder.
2. Enable **mm. AR Data Designer** and **Procedural Mesh Component**. Restart. Place **MMChart** in a lit level. Position the camera on the +X side facing −X. In Details enable **Demo** and click **Preview**.
3. Select columns, horizontal bars, line, pie or ring. Cylinders changes the shape of columns and bars. Adjust title, unit, text size, palette, height and spacing to fit the frame. A custom material overrides the palette. Leave room on the right for the circular chart legend.
4. Disable Demo. Supply Saved/chart.tsv using one of the two methods below. Click Preview to reload in the editor. Start Play for automatic updates. File accepts an absolute path or a path relative to Saved. Use one file per series.

### Local panel

![Data editing in Designer](designer-en.png)

Open **Designer.html** directly in Chrome or Edge. Enter figures or import CSV, TSV or JSON. Sort, check the 2D preview and save chart.tsv in Saved. Subsequent saves target the same file until the page reloads. If the browser downloads the file, copy it into Saved. The panel sends only names and values. Set the style in Unreal. Do not run the connector against the same output simultaneously.

### Python 3.9 or newer connector

Run one command at a time from the plugin directory. Ctrl+C stops the loop. No third-party modules required. On Windows replace python feed.py with .\Connect.ps1 to use the Unreal Python interpreter. Set MMAR_ENGINE for a custom Engine directory.

    python feed.py demo.csv "D:/Project/Saved/chart.tsv"
    python feed.py scores.xlsx "D:/Project/Saved/chart.tsv" --label City --value Score --sheet 1
    python feed.py results.json "D:/Project/Saved/chart.tsv" --root data.rows --label city --value stats.total --once
    python feed.py https://example.org/data "D:/Project/Saved/chart.tsv" --interval 5

Use UTF-8 CSV with commas or semicolons and label and value headers. JSON example [{"label":"Paris","value":72}]. For Excel, save an .xlsx with a header row and cached formula results. By default the connector falls back to A and B if standard headers are missing. Sheet numbers refer to sheetN.xml inside the workbook. Field mapping options apply to the connector.

JSON GET requests are limited to 4 MB and a five-second network timeout. When MMAR_TOKEN is set in the environment, the connector sends it as a Bearer token over HTTPS only, without redirects. Use trusted sources and destinations. The connector replaces the TSV atomically every two seconds by default, only when data changes. Errors preserve the previous data. Monitor the connector console as Unreal cannot detect upstream failures while the TSV remains readable.

### Live operation and limits

- One series of 1–64 rows. Keep rows in order to animate the same categories. Circular charts require non-negative values with a positive total. Other charts accept negatives. Zero maximum enables automatic scaling. Values exceeding a fixed maximum are rejected.
- Use Take, Out, Refresh and Freeze in Blueprint. Freeze suspends automatic polling. Start visible controls entry. Speed 4 gives a 0.25 s transition, about 6 frames at 25 fps. Labels immediately show the target value.
- Editor preview uses temporary components. After reopening a map, click Preview if needed. Before going on air check accents, long labels, contrast and framing with your camera. Camera tracking, keying, compositing and packaged games have not been validated.
- Source is included. build.ps1 expects E:/Epic Games and creates a temporary editor package. Third-party plugins may block this command. Published ZIPs were built in isolation where necessary. Test the connector with python test_feed.py. The repository includes test_ui.cjs (Playwright and Chrome) and smoke.py for a temporary Unreal host with Python enabled.
