# Journal des changements

## Prochaine version

**Corrections et nouveautés :**

- *V.Smile Art Studio* est jouable : la souris remplace le stylet de la tablette, et les dessins rangés dans l'album sont gardés d'une partie à l'autre.

- *Mes premiers clics* (*PC Pal Island*) est jouable dans ses versions française, anglaise, allemande et espagnole : la souris et le clavier du PC remplacent ceux du jeu. Les flèches déplacent aussi le curseur, Entrée et Espace cliquent, Retour arrière ouvre « Quitter ? » pendant une activité.

- Les jeux du *Clavier Tip Tap* (*Smart Keyboard*, *Teclado Interactivo*) sont jouables avec le clavier du PC. Les boutons Joueur 1 et Joueur 2 sont sur Origine et Fin, les couleurs sur 1, 2, 3 et 4 du pavé numérique (ou Ctrl avec les touches de couleur de la manette), et Ctrl+Retour arrière quitte.

- Dans ces jeux à clavier, les lettres et les chiffres ne servent plus de raccourcis de l'émulateur, sauf avec Ctrl.

- Lecteur de CD audio de la V.Flash : piste suivante, avance rapide et choix d'une piste dans la liste ne ramènent plus au menu de la console, et la pause coupe bien le son. Un CD audio (.cue) s'ouvre avec *Système > Exécuter un homebrew...*.

**Problèmes connus :**

- *Mes premiers clics* et les jeux du *Clavier Tip Tap* ont besoin d'un vrai BIOS V.Smile : sans lui, ils plantent ou se bloquent.

- La version allemande du *Clavier Tip Tap* (*Schreibspass*) n'a pas pu être essayée.

- Les jeux *V.Motion* se jouent au stick et aux boutons : les mouvements de la manette ne sont pas encore pris en charge.

## 3.1.0

**Corrections et nouveautés :**

- Les jeux V.Flash sont devenus jouables : l'émulateur ne sature plus le processeur et la 3D est bien plus rapide. Une course de *Cars* limitée à 2 cœurs passe de 12 à 59 images par seconde.

- Lancer un jeu V.Flash en `.zip` prend quelques secondes au lieu d'une trentaine, et les chargements en jeu sont plus courts. Ils ne tournent plus sans fin quand la vitesse du disque est réglée au-delà de 4x.

- Un appui bref sur une touche ne compte plus pour deux ou trois dans les menus V.Flash.

- Les boutons A, B, C et D de la manette V.Flash existent enfin : certaines questions restaient sans réponse possible (touches 1, 2, 3 et 4).

- Les portes et les chiffres des camions de *Cars* s'affichent, et le motif rose sur les personnages de *Bratz* a disparu. Les fondus au blanc de *Défis Sports* sont revenus.

- Environ un tiers des jeux V.Smile testés ignoraient la manette (*Wall-E*, *Ratatouille*, *Là-haut*…) : ils répondent maintenant.

- Les cartouches V.Smile de 16 Mo démarrent : *Cars 2*, *Shrek 4*, *Toy Story 3* et *Super WHY!* restaient sur un écran noir.

- *Freds Zahlen Rallye* ne plante plus au démarrage.

- Les jeux V.Smile Baby s'ouvrent sur la bonne console, même s'ils sont rangés avec les jeux V.Smile.

- 9 bonnes copies ont été ajoutées à la liste des jeux connus : elles s'ouvrent sans avertissement.

- Le son ne se coupe plus quand le PC est un peu trop lent, et il a moins de retard.

- Un écran de chargement montre la jaquette, le titre et la console, à la place d'une fenêtre noire.

- Les jaquettes V.Smile et V.Flash se téléchargent toutes seules. Cela se coupe dans les paramètres.

- La liste des jeux ne fige plus la fenêtre quand on l'actualise, et les jaquettes ne clignotent plus.

- La page des commandes a été refaite : photo de la V.Smile Baby, et flèches qui visent le bon bouton.

- Les couleurs des boutons suivent celles d'une manette Xbox, L2 et R2 sont reconnus, et les trois modes de la V.Smile Baby ont une touche.

- L'interface est entièrement traduite en français et en anglais, et les traductions espagnoles sont complétées.

- Le saut d'images et le plein écran au lancement fonctionnent : ces deux réglages ne faisaient rien.

- La version portable décompresse les jeux dans son propre dossier et efface les restes.

- Le logiciel s'appelle maintenant VDream Reborn et cherche ses mises à jour dans les versions de ce fork.

**Problèmes connus :**

- Un vrai BIOS est obligatoire pour la V.Flash et fortement conseillé pour la V.Smile : sans lui, environ la moitié des jeux V.Smile testés plantent ou n'affichent rien.

- Les boutons Aide et Menu de la V.Flash se règlent, mais n'ont encore aucun effet dans les jeux.

- Sur 2 cœurs, quelques jeux V.Flash restent sous les 60 images par seconde (*Bratz*, *Défis Sports*, *Shrek*).

- Augmenter la résolution ralentit beaucoup les jeux V.Flash.

- Aucune source de jaquettes n'a été trouvée pour la V.Smile Baby, et celles de la V.Flash sont des photos de disques étrangers.

- Les jeux ont été testés automatiquement pendant 1 min 30 à 2 minutes, pas jusqu'à la fin. La version Linux n'a pas été testée avec un jeu.
