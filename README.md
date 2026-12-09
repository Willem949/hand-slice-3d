# Hand Slice 3D

Jeu 3D de découpe piloté à la main : la webcam suit la paume en temps réel avec OpenCV (classifieur `palm.xml`), et le joueur tranche des fruits lancés dans une scène OpenGL.

**Projet académique, Télécom Saint-Étienne.**

## Architecture (MVC)

- `model/` : état du jeu, joueur, projectiles et physique
- `view/` : rendu OpenGL de la scène et des textures
- `controller/` : boucle de jeu, suivi de la main (OpenCV), entrées clavier et souris

## Lancer

Prérequis : Qt 6 (Qt Creator), OpenCV 4, une webcam.

1. Ouvrir `Projet_BDM.pro` dans Qt Creator.
2. Vérifier les chemins d'OpenCV dans le `.pro`.
3. Compiler et lancer : le dossier `textures/` doit être à côté de l'exécutable.

## Stack

C++, Qt, OpenCV, OpenGL
