#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include <QTimer>
#include <QLabel>
#include <QApplication>
#include <QMainWindow>
#include <QDockWidget>
#include "../model/GameModel.h"
#include "../model/PlayerModel.h"
#include "../controller/HandController.h"

// Classe principale gérant la logique du jeu
class GameController : public QObject
{
    Q_OBJECT

public:
    explicit GameController(GameModel *gameModel, PlayerModel *playerModel, QObject *parent = nullptr);
    ~GameController();

    // Méthodes de contrôle du jeu
    void initialize();               // Initialise le jeu
    void startGame();                // Démarre la partie
    void stopGame();                 // Arrête la partie
    void toggleHandDetection();      // Active/désactive la détection de main
    void toggleProjectileSpawning(); // Met en pause/reprend le lancement des projectiles

    HandController *getHandController() const { return handController; } // Accès au contrôleur de main
    QLabel *findVideoOutputLabel();                                      // Trouve le label pour l'affichage vidéo

public slots:
    void launchProjectile();                             // Lance un projectile
    void launchTestProjectile();                         // Lance un projectile de test
    void updateHandFromDetection(QPointF normalizedPos); // Met à jour la position de la main
    void processNextHandFrame();                         // Traite la prochaine image de la caméra

signals:
    void projectileCut(const QVector3D &cutPos, const QVector3D &cutNormal); // Signal de découpe de projectile

private:
    // Composants du jeu
    GameModel *gameModel;
    PlayerModel *playerModel;
    HandController *handController;

    // Timers
    QTimer launchTimer;        // Timer pour le lancement des projectiles
    QTimer handDetectionTimer; // Timer pour la détection de main

    // Méthodes utilitaires
    QVector3D calculateTargetOnCylinder(float cylinderRadius);                                                    // Calcule la position cible sur le cylindre
    void setCylinderIntersection(Projectile &projectile, const QVector3D &intersection, const QVector3D &normal); // Définit l'intersection avec le cylindre
};

#endif // GAMECONTROLLER_H
