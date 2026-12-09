#ifndef INPUTCONTROLLER_H
#define INPUTCONTROLLER_H

#include <QObject>
#include <QKeyEvent>
#include <QMouseEvent>
#include "../model/GameModel.h"
#include "../model/PlayerModel.h"
#include "../controller/GameController.h"

// Classe gérant les entrées utilisateur (clavier et souris)
class InputController : public QObject
{
    Q_OBJECT

public:
    explicit InputController(GameModel *gameModel, PlayerModel *playerModel,
                             GameController *gameController, QObject *parent = nullptr);

    // Traitement des événements d'entrée
    void handleKeyPress(QKeyEvent *event);                              // Gère les appuis de touches
    void handleMousePress(QMouseEvent *event, const QPoint &widgetPos); // Gère les clics souris
    void handleMouseRelease(QMouseEvent *event);                        // Gère le relâchement du clic
    void handleMouseMove(QMouseEvent *event, const QPoint &widgetPos);  // Gère le mouvement de la souris

private:
    // Références aux modèles et contrôleurs
    GameModel *gameModel;
    PlayerModel *playerModel;
    GameController *gameController;

    // Gestion des actions spécifiques
    void handleCameraChange();        // Change le mode de caméra
    void handleImmersiveToggle();     // Active/désactive le mode immersif
    void handleCylinderToggle();      // Affiche/masque le cylindre
    void handleHandDetectionToggle(); // Active/désactive la détection de main
    void handleQuit();                // Quitte l'application

    // Gestion des mouvements
    void handleFreeCameraMovement(int key); // Déplace la caméra libre
    void handleHandMovement(int key);       // Déplace la main avec le clavier
};

#endif // INPUTCONTROLLER_H
