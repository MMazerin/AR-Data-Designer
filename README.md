# mm. AR Data Designer · 0.5.0 alpha

[Français](#français) · [English](#english) · [ZIP Win64](https://github.com/MMazerin/AR-Data-Designer/releases/tag/v0.5.0-alpha)

![Cycle dans Unreal / Unreal preview cycle](Tracks.gif)

| Colonnes · Columns | Classement · Horizontal bars |
| --- | --- |
| ![Colonnes / Columns](STYLE_BARS.png) | ![Classement / Horizontal bars](STYLE_HORIZONTAL.png) |
| **Courbe · Line** | **Anneau · Ring** |
| ![Courbe / Line](STYLE_LINE.png) | ![Anneau / Ring](STYLE_RING.png) |

[Typographie en relief · Extruded text](Typography.png) · [Camembert · Pie](STYLE_PIE.png) · Unreal Engine 5.6 · 960 × 540

## Français

Créez un graphique 3D dans Unreal Editor et faites évoluer ses valeurs depuis un tableur, un fichier, une API ou le panneau local Designer. Aucun compte en ligne requis pour utiliser le plugin.

### Première scène

1. Fermez le projet. Décompressez l’archive de votre version UE dans son dossier Plugins. Vérifiez le chemin Plugins/MMARData/MMARData.uplugin. Pour une mise à niveau, conservez vos données et remplacez le dossier complet de l’ancienne version.
2. Activez **mm. AR Data Designer**, **Text 3D** et **Procedural Mesh Component**. Redémarrez. Placez **MMChart** dans un niveau éclairé. Placez la caméra du côté +X, orientée vers −X. Dans Détails, cochez **Démonstration** puis **Aperçu**.
3. Choisissez colonnes, classement horizontal, courbe, camembert ou anneau. Le bouton Cylindres modifie la forme des colonnes et barres. Ajustez titre, unité, corps, palette, hauteur et espacement en fonction du cadre. Une matière personnalisée remplace la palette. Laissez de la place à droite pour la légende circulaire.
4. Décochez Démonstration. Fournissez le fichier Saved/chart.tsv par une des deux méthodes ci-dessous. Cliquez sur Aperçu pour relire dans l’éditeur. Lancez Play pour les mises à jour automatiques. Fichier accepte un chemin absolu ou relatif au dossier Saved. Utilisez un fichier par série.

### Choisir une police et extruder les lettres

Dans **Détails → mm → Typographie**, choisissez un asset **Font** dans **Police commune**. Pour une exception, ouvrez **Titre**, **Libellés** ou **Valeurs** et choisissez une autre police. Effacez ce choix pour hériter de la police commune. Activez les pistes indépendantes pour séparer des libellés et des chiffres affichés ensemble.

- Pour du relief, importez un TTF ou OTF dans le navigateur de contenu et créez un asset Font en mode Runtime. Sélectionnez la police, puis essayez **Profondeur** 3 cm et **Biseau** 0,2 cm. La profondeur est exprimée avant la mise à l’échelle animée. Le biseau est limité à la moitié de la profondeur.
- Une police Runtime utilise Text 3D même à profondeur nulle. Sans police Runtime, une profondeur positive utilise la police par défaut de Text 3D. Les polices Offline sont destinées au texte plat. Les lettres 3D utilisent leur propre matière teintée. Pour les compteurs rapides, testez la charge de reconstruction des chiffres ou conservez des valeurs plates sans police Runtime.

**Contrôle visuel** — Dans un projet temporaire vide avec Python activé sous UE 5.6, lancez capture_type.py depuis l’éditeur pour mesurer les neuf positions et exporter Typography.png. Le script ferme l’éditeur de test uniquement en mode RenderOffscreen. Pour le cycle animé, capture_tracks.py exporte 110 images et encode_tracks.cjs les assemble avec Node.js et sharp. Les deux matières sources sont fournies dans Content. Le script make_materials.py sert à les recréer dans un plugin vide sous UE 5.0.

### Animer séparément les objets et les textes

Sur **MMChart → Détails → mm → Pistes**, cochez **Pistes indépendantes**. Ce mode est désactivé par défaut pour conserver le mouvement des scènes existantes. Les quatre pistes **Objets 3D**, **Libellés**, **Valeurs** et **Titre** ont chacune trois phases. Le corps, la couleur et le décalage des valeurs se règlent aussi séparément.

1. Dépliez **Entrée**, **Mise à jour** ou **Sortie** et choisissez **Coupe**, **Translation** locale en cm, **Rotation** en degrés, **Échelle** relative XYZ, **Fondu** ou **Combinaison**. Pour neutraliser un axe en combinaison, utilisez 0 pour le déplacement et la rotation, 1 pour l’échelle. Une opacité minimale de 1 supprime la variation d’opacité.
2. Chaque phase hérite des réglages communs. Cochez **Temps indépendants** pour modifier délai, durée, décalage, ordre et courbe sur cette piste. À la mise à jour, l’effet atteint son maximum à mi-progression puis revient au repos pendant que les données prennent leur nouvelle valeur.
3. Essayez une entrée du titre en fondu sur 0,44 s, des colonnes en combinaison sur 0,72 s avec 0,12 s de décalage, des libellés en translation et des valeurs en échelle après 0,40 s. Lancez **Cycle complet**. [Voir aussi le mouvement classique](Motion.gif).

**Matières** — Fondu et Combinaison utilisent une matière translucide Unreal pendant toute la piste, y compris au repos. Elle remplace la matière de texte ou les matières de surface et de trait concernées. Pour conserver votre shader 3D, cochez **Fondu avec la matière personnalisée** et indiquez son paramètre scalaire d’opacité (Opacity par défaut). Le shader doit gérer la transparence. Une matière opaque ne peut pas produire ce fondu.

### Prévisualiser les animations dans Unreal

Sélectionnez un seul **MMChart** dans le niveau. Activez **Démonstration** ou chargez une série valide. Dans **Détails → mm → Aperçu**, cliquez sur **Entrée**, **Mise à jour**, **Sortie** ou **Cycle complet**. Aucun lancement de Play requis. Pour reprendre après une pause, cliquez de nouveau sur **Pause ou reprise**. **Arrêter et restaurer** réaffiche les valeurs chargées. Le bouton Aperçu d’origine donne une vue statique.

- Activez **Boucle** et réglez **Ralenti** à 0,25 pour lire à un quart de la vitesse. **Temps de lecture du graphique** ajoute une pause après l’entrée et après la mise à jour dans le cycle d’essai.
- Pour inspecter une pose, activez **Position manuelle**, choisissez **Phase à examiner** et déplacez **Position (%)** entre 0 et 100. Désactivez la position manuelle pour revenir à la vue statique. Une modification dans Détails reconstruit l’aperçu. Relancez la lecture après réglage.
- **Valeurs de départ** sert uniquement à simuler la mise à jour. Par défaut, les valeurs sont décalées d’une ligne, ou la valeur unique part de zéro. Le cycle passe de la série simulée à la série réelle puis la masque. Les fichiers restent intacts.

Dans **mm → Animation**, dépliez chaque phase. Réglez la durée par élément, l’attente initiale, le décalage entre départs et l’ordre. Le centre et les bords déclenchent des paires symétriques. Une durée nulle déclenche un changement instantané une fois le délai écoulé. La vitesse globale 4 correspond à 1×. À 8, les trois phases durent deux fois moins longtemps.

| Exemple à 25 i/s | Durée par élément | Décalage | Ordre | Courbe |
| --- | --- | --- | --- | --- |
| Entrée | 0,64 s · 16 images | 0,12 s · 3 images | Dans l’ordre | Décélération |
| Mise à jour | 0,72 s · 18 images | 0,08 s · 2 images | Depuis le centre | Accélération et freinage |
| Sortie | 0,56 s · 14 images | 0,08 s · 2 images | Inverse | Accélération |

Avec quatre lignes, sans délai initial et avec deux pauses de 0,6 s, cet exemple dure 3,8 s. La vidéo inclut la dernière pose. Réglez l’exposant de 1 à 8 pour les courbes de puissance. Pour une **courbe personnalisée**, assignez un asset Curve Float allant de (0, 0) à (1, 1). La sortie est bornée entre 0 et 1. Sans asset, la progression est linéaire.

**En direct** — Take et Out pilotent la visibilité. Les nouvelles séries valides déclenchent la phase de mise à jour. Une interruption repart de la position courante. Les lignes sont associées par index. Conservez leur ordre et leur nombre pour des transitions continues. Le compteur animé suit les valeurs avec deux décimales puis retrouve le format du fichier. Désactivez-le pour afficher directement la cible. Les parts circulaires partagent un total commun et sont renormalisées ensemble. Le titre reste visible tant qu’au moins un élément apparaît. Le cycle d’essai, la boucle, le ralenti et le curseur restent réservés à l’éditeur.

### Régler le style dans Unreal

Sélectionnez MMChart et ouvrez Détails → mm. Les distances sont en centimètres dans le repère local de l’acteur. Vu depuis +X, −Y va vers la droite et +Z vers le haut. Les listes suivent l’ordre des lignes, à partir de 0.

| Groupe | Réglages |
| --- | --- |
| Design et Volumes | Espacement entre centres, largeur des barres, profondeur sur X, taille des points, épaisseur du trait et ombres. Largeur et profondeur à 0 conservent le calcul automatique. |
| Disques et anneaux | Rayon intérieur relatif, angle initial et jour en degrés, écartement radial, résolution de 12 à 512 segments, marge et interligne de légende. Une profondeur par secteur positive remplace la profondeur commune. Le jour est limité pour conserver les petites parts. |
| Textes | Nom, valeur, les deux ou rien. Positionnez le titre et les libellés séparément avec leurs décalages et rotations. Ajustez l’approche et la couleur du titre. Utilisez Décalages par ligne pour une correction ponctuelle. L’ancrage base, centre ou extrémité concerne les barres et la courbe. Sur les disques, le décalage déplace aussi la pastille de légende. |
| Shaders | La matière par ligne prime sur la matière commune. Le trait et les textes peuvent recevoir leur propre matière. Choisissez une matière compatible Text Render pour les caractères. |

**Matières personnalisées.** Pour teinter une matière, exposez un paramètre vectoriel Color ou indiquez son nom exact, puis activez Appliquer la palette aux matières. Ajoutez les paramètres scalaires et textures par nom, par exemple Roughness = 0,25 et Metallic = 0,8 si la matière les expose. Les paramètres absents restent sans effet. La matière de base fournie par le moteur expose Color. Les faces circulaires utilisent des UV plans, les tranches répètent la texture par segment. Une matière dédiée au trait ou au texte conserve ses propres paramètres.

**Exemple.** Pour l’anneau illustré, réglez la taille à 120, le rayon intérieur à 0,68, l’angle à −24°, le jour à 3°, l’écartement à 9 et les profondeurs à 44, 30, 66 et 22. Dans Blueprint, appelez Appliquer le style après une série de modifications pour actualiser les données en mémoire sans attendre le prochain fichier.

### Transférer un style depuis Designer

Dans Designer.html, réglez Style du graphique et cliquez sur Exporter le style. Placez MMStyle.json dans le dossier Saved du projet. Activez Python Editor Script Plugin, sélectionnez les acteurs MMChart et exécutez ApplyStyle.py depuis le menu Python de l’éditeur. L’opération est annulable. Elle modifie les propriétés sélectionnées sans enregistrer le niveau. Le préréglage transfère le type, les couleurs et les champs visibles du panneau. L’aperçu 2D est indicatif. Les matières, décalages individuels et paramètres 3D avancés restent dans Unreal. L’import de style et la mise à jour des données sont indépendants.

### Panneau local

![Édition des données dans Designer](designer-en.png)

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
- Dans Blueprint, utilisez Take, Out, Refresh et Freeze. Freeze suspend la lecture automatique. Visible au départ règle l’entrée. La durée par défaut est de 0,25 s par élément.
- L’aperçu en éditeur utilise des composants temporaires. Après réouverture d’une carte, cliquez sur Aperçu si nécessaire. Pour l’antenne, contrôlez les accents, les noms longs, le contraste et le cadrage avec votre caméra. Aucun suivi de caméra, détourage, compositing ou jeu empaqueté validé.
- Les sources sont incluses. build.ps1 utilise E:/Epic Games et crée un paquet éditeur temporaire. Des plugins tiers du poste peuvent empêcher cette commande. Les ZIP publiés ont été produits avec des compilations isolées quand nécessaire. Testez le connecteur avec python test_feed.py. Le dépôt inclut test_ui.cjs (Playwright et Chrome) et smoke.py pour un hôte Unreal temporaire avec Python activé.

## English

Create a 3D chart in Unreal Editor and update its values from a spreadsheet, file, API or the local Designer panel. No online account is required to use the plugin.

### First scene

1. Close the project. Extract the archive matching your UE version into its Plugins folder. Check for Plugins/MMARData/MMARData.uplugin. When upgrading, preserve your data and replace the entire previous plugin folder.
2. Enable **mm. AR Data Designer**, **Text 3D** and **Procedural Mesh Component**. Restart. Place **MMChart** in a lit level. Position the camera on the +X side facing −X. In Details enable **Demo** and click **Preview**.
3. Select columns, horizontal bars, line, pie or ring. Cylinders changes the shape of columns and bars. Adjust title, unit, text size, palette, height and spacing to fit the frame. A custom material overrides the palette. Leave room on the right for the circular chart legend.
4. Disable Demo. Supply Saved/chart.tsv using one of the two methods below. Click Preview to reload in the editor. Start Play for automatic updates. File accepts an absolute path or a path relative to Saved. Use one file per series.

### Choose a font and extrude letters

In **Details → mm → Typography**, pick a **Font** asset under **Shared font**. To override it, expand **Title**, **Labels** or **Values** and pick another font. Clear the override to inherit the shared font. Enable independent tracks to separate labels and numbers shown together.

- For relief, import a TTF or OTF in the Content Browser and create a Runtime Font asset. Choose it and try **Depth** 3 cm and **Bevel** 0.2 cm. Depth is measured before animated scaling. Bevel is limited to half the depth.
- A Runtime font uses Text 3D even at zero depth. Without a Runtime font, positive depth uses the Text 3D default font. Offline fonts are for flat text. 3D letters have their own tinted material. For fast counters, benchmark digit mesh rebuilds or keep flat values without a Runtime font.

**Visual checks** — In an empty temporary project with Python enabled in UE 5.6, run capture_type.py from the editor to measure nine positions and export Typography.png. The script closes the test editor only in RenderOffscreen mode. For the animated cycle, capture_tracks.py exports 110 frames and encode_tracks.cjs assembles them using Node.js and sharp. Both source materials are included in Content. Use make_materials.py to recreate them in an empty plugin in UE 5.0.

### Animate objects and text separately

On **MMChart → Details → mm → Tracks**, enable **Independent tracks**. This mode is off by default to preserve motion in existing scenes. **3D objects**, **Labels**, **Values** and **Title** each have three phases. Value size, color and offset are also independent.

1. Expand **Entry**, **Update** or **Exit** and choose **Cut**, local **Translate** in cm, **Rotate** in degrees, relative XYZ **Scale**, **Fade** or **Combine**. To keep an axis unchanged in Combine, use 0 for translation and rotation, 1 for scale. Minimum opacity of 1 disables opacity changes.
2. Each phase inherits shared settings. Enable **Override timing** to change delay, duration, stagger, order and easing on that track. During updates, the effect peaks halfway through the eased progression and returns to rest as the data reaches its new value.
3. Try a 0.44 s title fade, a 0.72 s combined column entrance staggered by 0.12 s, sliding labels and scaling values after 0.40 s. Play the full cycle. [See the classic motion too](Motion.gif).

**Materials** — Fade and Combine use an Unreal translucent material throughout the track, including at rest. It replaces the affected text material or surface and stroke materials. To keep your 3D shader, enable **Fade with custom material** and specify its opacity scalar parameter (Opacity by default). The shader must support transparency. An opaque material cannot fade this way.

### Preview animations in Unreal

Select a single **MMChart** in the level. Enable **Demo** or load a valid series. In **Details → mm → Preview**, click **Entry**, **Update**, **Exit** or **Full cycle**. Play mode is unnecessary. Click **Pause or resume** again to continue. **Stop and restore** restores the loaded values. The original Preview button shows a static pose.

- Enable **Loop** and set **Playback rate** to 0.25 for quarter speed. **Hold** adds a pause after entry and another after the update during the preview cycle.
- To inspect a pose, enable **Manual scrub**, choose **Scrub phase** and move **Position (%)** from 0 to 100. Disable manual scrub to return to the static view. Changes in Details rebuild the preview. Restart playback after editing.
- **Preview start values** only simulates the update. By default values rotate by one row, or a single value starts at zero. The cycle moves from simulated to actual data, then hides it. Source files remain unchanged.

In **mm → Animation**, expand each phase. Set duration per item, start delay, stagger between starts and playback order. Center out and edges in trigger symmetric pairs. Zero duration switches instantly after the delay. Global speed 4 means 1×. At 8 all three phases take half as long.

| Example at 25 fps | Duration per item | Stagger | Order | Easing |
| --- | --- | --- | --- | --- |
| Entry | 0.64 s · 16 frames | 0.12 s · 3 frames | Forward | Ease out |
| Update | 0.72 s · 18 frames | 0.08 s · 2 frames | Center out | Ease in-out |
| Exit | 0.56 s · 14 frames | 0.08 s · 2 frames | Reverse | Ease in |

With four rows, no start delay and two 0.6 s holds, this example lasts 3.8 s. The clip includes the final pose. Set the exponent from 1 to 8 for power curves. For a **custom curve**, assign a Curve Float asset from (0, 0) to (1, 1). Output is clamped between 0 and 1. Without an asset, progress is linear.

**Live operation** — Take and Out control visibility. New valid series trigger the update phase. Interruptions resume from the current pose. Rows match by index. Keep order and count stable for continuous transitions. The animated counter follows values with two decimals and restores the original formatting at the end. Disable it for immediate target labels. Radial slices share a total and normalize together. The title remains visible while any item is visible. The test cycle, loop, playback rate and scrub controls are editor-only.

### Styling in Unreal

Select MMChart and open Details → mm. Distances are in centimetres in actor-local space. Viewed from +X, −Y points right and +Z points up. Arrays follow row order starting at 0.

| Group | Controls |
| --- | --- |
| Design and Volumes | Centre spacing, bar width, X depth, marker size, stroke width and shadows. Set width and depth to 0 for automatic sizing. |
| Radial | Relative inner radius, starting angle and gap in degrees, radial separation, 12 to 512 segments, legend margin and line spacing. Positive per-slice depth overrides shared depth. The gap is limited to preserve small slices. |
| Text | Name, value, both or neither. Set title and label offsets and rotations separately. Adjust tracking and title colour. Use per-row offsets for individual corrections. Baseline, centre and tip anchors apply to bars and lines. For circular charts offsets move the legend swatch as well. |
| Shaders | Per-row material takes precedence over the shared material. Lines and labels can use dedicated materials. Use a Text Render compatible material for lettering. |

**Custom materials.** To tint a material expose a Color vector parameter or specify its exact name, then enable Tint custom materials. Add named scalar and texture parameters, for example Roughness = 0.25 and Metallic = 0.8 if exposed by the material. Missing parameters have no effect. The default engine material exposes Color. Circular faces use planar UVs and side walls repeat the texture per segment. Dedicated stroke and text materials keep their own parameters.

**Example.** For the illustrated ring set size to 120, inner ratio to 0.68, angle to −24°, gap to 3°, explode to 9 and slice depths to 44, 30, 66 and 22. In Blueprint call Apply style after a batch of changes to refresh cached data without waiting for another file.

### Transfer a style from Designer

In Designer.html adjust Chart style and click Export style. Place MMStyle.json in the project’s Saved folder. Enable Python Editor Script Plugin, select MMChart actors and run ApplyStyle.py from the editor Python menu. The operation supports undo. It changes selected properties without saving the level. The preset transfers chart type, colours and the visible panel fields. The 2D preview is approximate. Materials, per-row offsets and advanced 3D settings remain in Unreal. Style import and data updates are independent.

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
- Use Take, Out, Refresh and Freeze in Blueprint. Freeze suspends automatic polling. Start visible controls entry. Default duration is 0.25 s per item.
- Editor preview uses temporary components. After reopening a map, click Preview if needed. Before going on air check accents, long labels, contrast and framing with your camera. Camera tracking, keying, compositing and packaged games have not been validated.
- Source is included. build.ps1 expects E:/Epic Games and creates a temporary editor package. Third-party plugins may block this command. Published ZIPs were built in isolation where necessary. Test the connector with python test_feed.py. The repository includes test_ui.cjs (Playwright and Chrome) and smoke.py for a temporary Unreal host with Python enabled.
