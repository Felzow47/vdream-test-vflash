# VDream Reborn - émulateur V.Smile, V.Smile Baby et V.Flash

<p align="center"><img src="assets/img/logo.png" width="420" alt="VDream Reborn"></p>

[English version](README.en.md)

Émulateur et débogueur libre pour les consoles éducatives VTech : **V.Smile** (2004), **V.Smile Baby**
(2006) et **V.Flash / V.Smile Pro** (2006). Le but est de garder jouable ce morceau de patrimoine, y
compris sur un PC modeste. L'interface est en **français, anglais et espagnol**.

Il n'est pas fait pour un jeu en particulier : Disney, Shrek, Bratz, Spider-Man, Scooby-Doo, Dora, Bob
l'éponge… Les jeux testés sur chaque console sont comptés dans [État](#état).

**VDream Reborn est un fork de [V.Dream](https://github.com/fodsoft/vdream)**, créé par FODSOFT (Néo
Foderé de Frutos). À la base, je voulais proposer ces corrections en pull request, mais elles sont
désactivées sur le dépôt d'origine : le fork vit donc sa propre vie.

> [!IMPORTANT]
> **Aucun jeu ni BIOS n'est fourni.** Il faut utiliser vos propres copies.

> [!CAUTION]
> **Disclaimer - usage d'IA**
>
> Les changements de ce fork ont été écrits en grande partie **avec l'aide d'outils d'IA**.
>
> Le résultat reste un outil maison : il peut contenir des bugs, des régressions, ou des choix discutables. **Les retours, issues et PR sont les bienvenus** - surtout si vous préférez corriger à la main plutôt que via un prompt.

---

## Sommaire

- [Captures](#captures)
- [Fonctions](#fonctions)
- [Différences avec V.Dream](#différences-avec-vdream)
- [État](#état)
- [Limites connues](#limites-connues)
- [Utilisation](#utilisation)
- [Compilation](#compilation)
- [Structure du projet](#structure-du-projet)
- [Licence et crédits](#licence-et-crédits)

---

## Captures

### Liste des jeux

| Liste | Jaquettes |
|---|---|
| ![Liste](assets/captures/library_list_fr.png) | ![Jaquettes](assets/captures/library_covers_fr.png) |

### En jeu

| V.Flash | V.Smile | V.Smile Baby |
|---|---|---|
| ![Shrek le Troisième](assets/captures/game_vflash_2.png)<br>*Shrek le Troisième* | ![La Petite Sirène](assets/captures/game_vsmile_3.png)<br>*La Petite Sirène* | ![L'Arche de Noé](assets/captures/game_vsmilebaby_2.png)<br>*L'Arche de Noé* |
| ![Bratz Fashion Pixiez](assets/captures/game_vflash_3.png)<br>*Bratz Fashion Pixiez* | ![Superman](assets/captures/game_vsmile_2.png)<br>*Superman* | ![Un Jour à la Ferme](assets/captures/game_vsmilebaby_3.png)<br>*Un Jour à la Ferme* |
| ![Cars](assets/captures/game_vflash.png)<br>*Cars* | ![Cars](assets/captures/game_vsmile.png)<br>*Cars* | ![Mickey](assets/captures/game_vsmilebaby.png)<br>*Mickey* |

### Chargement

<img src="assets/captures/loading_fr.png" width="450" alt="Écran de chargement">

### Commandes

| V.Flash | V.Smile | V.Smile Baby |
|---|---|---|
| ![V.Flash](assets/captures/controls_vflash_fr.png) | ![V.Smile](assets/captures/controls_vsmile_fr.png) | ![V.Smile Baby](assets/captures/controls_vsmilebaby_fr.png) |

### À propos

<img src="assets/captures/about_fr.png" width="376" alt="À propos">

---

## Fonctions

- **Trois consoles dans un seul logiciel** : V.Smile (jeux V.Smile Motion compris), V.Smile Baby et V.Flash / V.Smile Pro.
- **Liste des jeux** en mode Liste ou Jaquettes, avec les jaquettes V.Smile et V.Flash téléchargées toutes seules. Vos
  propres images ne sont jamais remplacées, et tout se coupe dans *Paramètres › Général*.
- **Écran de chargement** avec la jaquette, le titre et la console, jusqu'à la première image du jeu.
- **Clavier et manette**, avec la photo de la manette de chaque console dans *Paramètres › Commandes*. Sur une manette
  Xbox, chaque couleur de la console tombe sur le bouton de la même couleur.
- **Jeux à accessoire** jouables avec la souris et le clavier du PC :
  - ***V.Smile Art Studio*** : la souris remplace le stylet de la tablette, et l'album garde les dessins.
  - ***Mes premiers clics*** (*PC Pal Island*) : la souris et le clavier remplacent ceux du jeu. Les flèches déplacent
    aussi le curseur, Entrée et Espace cliquent.
  - ***Clavier Tip Tap*** (*Smart Keyboard*, *Teclado Interactivo*) : Joueur 1 et Joueur 2 sont sur Origine et Fin, les
    couleurs sur 1, 2, 3 et 4 du pavé numérique, et Ctrl+Retour arrière quitte.
- **Lecteur de CD audio de la V.Flash** : ouvrez un `.cue` avec *Système › Exécuter un homebrew...*.
- **Sauvegardes d'état**, retour en arrière, ralenti et avance rapide.
- **Version portable** : réglages, sauvegardes et jeux décompressés restent dans son dossier.
- **Débogueur** : registres, mémoire, sprites et modèles 3D.

---

## Différences avec V.Dream

| | V.Dream d'origine (2.0.0) | VDream Reborn |
|---|---|---|
| **Vitesse des jeux V.Flash** | processeur saturé, 12 fps dans une course de *Cars* sur 2 cœurs | 59 fps dans la même course |
| **Lancer un jeu V.Flash en `.zip`** | 34 s pour *Cars* | 5 s la première fois, puis 2 s |
| **Menus V.Flash** | un appui compte pour 2 ou 3 | un appui compte pour un |
| **Boutons A, B, C, D de la V.Flash** | absents, certaines questions restent sans réponse possible | touches 1, 2, 3 et 4, ou la manette |
| **Image V.Flash** | portes et chiffres manquants dans *Cars*, motif rose dans *Bratz* | affichage corrigé |
| **CD audio sur V.Flash** | changer de piste ramène au menu de la console | tous les boutons du lecteur marchent |
| **Manette V.Smile** | ignorée par environ un tiers des jeux testés (*Wall-E*, *Ratatouille*, *Là-haut*…) | reconnue |
| **Grosses cartouches V.Smile** | écran noir (*Cars 2*, *Shrek 4*, *Toy Story 3*, *Super WHY!*) | elles démarrent |
| **Art Studio, Mes premiers clics, Clavier Tip Tap** | bloqués sans leur accessoire | jouables à la souris et au clavier |
| **Son** | coupures quand le PC est trop lent | plus de coupures : le son ralentit avec le jeu |
| **Dossier de gros `.zip`** | la fenêtre se fige pendant l'actualisation | elle reste fluide |
| **Au lancement d'un jeu** | fenêtre noire | écran de chargement |
| **Jaquettes** | à ajouter à la main | téléchargées toutes seules pour V.Smile et V.Flash |

Le détail de chaque version est dans le [journal des changements](CHANGELOG.md).

### Mesures

Sur un PC de bureau puissant (24 threads). « 2 cœurs » veut dire que l'émulateur était limité à 2 cœurs de ce
PC : **un vrai petit PC sera plus lent**.

| Mesure | V.Dream d'origine | VDream Reborn |
|---|---|---|
| Course de *Cars* (V.Flash), limitée à 2 cœurs | 12 fps | 59 fps |
| Menu de *Cars*, vitesse maximale sans limite | 59 fps | 196 fps |
| Ouvrir *Cars* en `.zip` | 34 s | 5 s la première fois, puis 2 s |
| Charger un niveau de *Cars* | 16 s | 11 s |
| Actualiser un dossier de 50 `.zip` V.Flash | fenêtre figée environ 150 s en tout | aucun gel mesuré |

Un jeu de chaque série V.Flash (10 en tout), limité à 2 cœurs, sur 2 minutes de jeu automatique : entre 61 et
142 fps en moyenne. Pour la plupart, les passages les plus lourds descendent entre 40 et 55 fps.

---

## État

| Console | Testé | Résultat |
|---|---|---|
| **V.Smile** | 226 fichiers de jeu (toutes langues), 90 s chacun, avec un vrai BIOS | ✅ 223 s'affichent et répondent à la manette ; les 3 autres sont des copies incomplètes ou abîmées |
| **V.Smile Baby** | 29 fichiers de jeu, 90 s chacun, avec un vrai BIOS | ✅ tous tournent |
| **V.Flash / V.Smile Pro** | 50 jeux, 2 min chacun, avec un vrai BIOS, avec et sans appui sur les touches | ✅ tous démarrent, répondent aux touches, aucun plantage |

Ce sont des tests automatiques : ils ouvrent chaque jeu, appuient sur les boutons, et vérifient l'image, le
son et les plantages. **Ils ne disent pas qu'un jeu se termine.**

---

## Limites connues

- **V.Smile sans BIOS** : environ la moitié des jeux testés plantent ou n'affichent rien. Utilisez un vrai BIOS.
  *Mes premiers clics* et le *Clavier Tip Tap* ne marchent pas sans lui.
- **V.Smile Motion** : les jeux V.Motion se jouent au stick et aux boutons. Les mouvements de la manette ne sont pas
  encore pris en charge.
- **Accessoires V.Smile non émulés** : le tapis de *Défi Gym* (*Jammin' Gym Class*), le livre Smartbook et le V.Link.
- **Clavier Tip Tap** : la version allemande (*Schreibspass*) n'a pas pu être essayée.
- **Langue du BIOS** : le réglage agit sur la V.Smile, pas sur la V.Smile Baby ni sur la V.Flash. Il ne traduit
  pas les jeux.
- **Carte graphique** : en résolution x1, c'est le processeur qui dessine tout, donc DirectX, OpenGL et Vulkan
  ne changent rien. En x2, un jeu V.Flash tourne environ deux fois moins vite (mesuré sur *Cars*).
- **Jaquettes** : pour la V.Flash, ce sont des photos de disques et aucune n'est française. Aucune source trouvée
  pour la V.Smile Baby.
- **Fenêtre séparée** : les messages affichés dans le jeu restent en anglais, et il n'y a pas d'écran de chargement.
- **Boutons Aide et Menu de la V.Flash** : ils se règlent, mais n'ont encore aucun effet dans les jeux.
- **V.Flash sur 2 cœurs** : *Bratz* et *Défis Sports* restent autour de 50 fps en jeu, et *Shrek* descend
  à 41 fps par moments.
- **Jamais testé ici** : un vrai petit PC, Linux, Android et Windows ARM.

---

## Utilisation

1. Téléchargez la dernière version dans les [Releases](https://github.com/Felzow47/vdream-reborn/releases) :
   installeur ou version portable pour Windows, AppImage pour Linux. Puis lancez `vdream.exe`.
2. Dans *Paramètres › Général*, choisissez le dossier de jeux de chaque console et vos fichiers BIOS.
3. Double-cliquez sur un jeu.

| Console | Jeux | BIOS |
|---|---|---|
| V.Smile | `.bin`, `.rom`, `.vsm` | fortement conseillé |
| V.Smile Baby | `.bin`, `.rom`, `.vsm` | facultatif |
| V.Flash / V.Smile Pro | `.cue` + `.bin`, `.iso`, `.img`, `.chd` | **obligatoire** |

Les archives (`.zip`, `.7z`, `.rar`…) sont acceptées pour les trois consoles.

**Portable ou installé** : si un fichier `portable.txt` se trouve à côté de `vdream.exe`, les réglages, les
sauvegardes et les jeux décompressés restent dans ce dossier. Sinon, ils vont dans `%APPDATA%\VDream`.

---

## Compilation

Il faut CMake, Ninja, un compilateur C/C++ et **Qt 6**. Ce fork est compilé et testé sous Windows 11 avec
Qt 6.10.2 et MinGW 13.1 :

```powershell
cmake -S . -B build/gui -G Ninja -DCMAKE_BUILD_TYPE=Release -DVDREAM_BUILD_GUI=ON -DCMAKE_PREFIX_PATH=C:/Qt/6.10.2/mingw_64
cmake --build build/gui --parallel
```

Le programme est ensuite dans `build/gui/bin/vdream.exe`. `make help` liste les autres cibles (Visual Studio,
Linux, Android, WebAssembly), héritées du projet d'origine.

**Publier une version** : un push normal ne compile rien sur GitHub. C'est un tag qui lance la compilation et publie, et
son numéro devient celui du programme :

```powershell
git push origin main
git tag vX.Y.Z
git push origin vX.Y.Z
```

On peut aussi passer par *Actions › build › Run workflow*. Une version déjà publiée n'est jamais remplacée. Le
texte de la page vient de [CHANGELOG.md](CHANGELOG.md).

---

## Structure du projet

```
core/        # vdcore : émulation des trois consoles, son, rendu, sauvegardes d'état
gui/         # interface Qt : bibliothèque, réglages, jaquettes, traductions
debugger/    # débogueur : registres, mémoire, sprites, modèles 3D
updater/     # recherche et installation des mises à jour
installer/   # installeurs Windows et Linux
tests/       # cartouches de test et outil de mesure V.Flash
docs/        # documentation du matériel V.Smile et V.Flash
```

---

## Licence et crédits

Sous licence [GNU GPL v3](LICENSE), comme le projet d'origine.

- **VDream Reborn** : [Felzow47](https://github.com/Felzow47)
- **V.Dream**, le projet d'origine : © 2026 FODSOFT™, Néo Foderé de Frutos
- La partie V.Flash de V.Dream s'inspire de [VFlashEm](https://github.com/WizzardSK/flashem-libretro/) de WizzardSK
- Jaquettes V.Smile : [libretro-thumbnails](https://github.com/libretro-thumbnails/VTech_-_V.Smile)
- Photos des disques V.Flash : [Internet Archive](https://archive.org/details/VTechVFlashManuals_201710)

VDream Reborn est un projet **indépendant**. Il n'est ni affilié à FODSOFT™ ou à VTech®, ni approuvé par eux.
