#ifndef GAMEMODEL_H
#define GAMEMODEL_H

#include <QObject>
#include <QVector3D>
#include <QList>
#include <QOpenGLTexture>
#include "../model/ProjectileModel.h"

// Classe principale gérant l'état du jeu et la logique de gameplay
class GameModel : public QObject
{
    Q_OBJECT

public:
    explicit GameModel(QObject *parent = nullptr);
    ~GameModel();

    // Gestion de l'état du jeu
    int getScore() const { return score; }         // Récupère le score actuel
    int getHighScore() const { return highScore; } // Récupère le meilleur score
    void incrementScore();                         // Incrémente le score
    void resetGame();                              // Réinitialise la partie

    // Gestion des projectiles
    const QList<Projectile> &getProjectiles() const { return projectiles; }             // Liste des projectiles actifs
    void addProjectile(const Projectile &p);                                            // Ajoute un nouveau projectile
    void removeProjectile(int index);                                                   // Supprime un projectile
    void updateProjectiles(float deltaTime);                                            // Met à jour la position des projectiles
    void cutProjectile(int index, const QVector3D &cutPos, const QVector3D &cutNormal); // Coupe un projectile

    // Propriétés du disque (pour la détection de collision)
    void setDiskPosition(const QVector3D &pos) { diskPosition = pos; } // Définit la position du disque
    QVector3D getDiskPosition() const { return diskPosition; }         // Récupère la position du disque
    void setDiskNormal(const QVector3D &norm) { diskNormal = norm; }   // Définit la normale du disque
    QVector3D getDiskNormal() const { return diskNormal; }             // Récupère la normale du disque
    void setDiskRadius(float rad) { diskRadius = rad; }                // Définit le rayon du disque
    float getDiskRadius() const { return diskRadius; }                 // Récupère le rayon du disque

    // Paramètres du jeu
    bool isImmersiveMode() const { return immersiveMode; }        // Vérifie si le mode immersif est activé
    void setImmersiveMode(bool enabled);                          // Active/désactive le mode immersif
    bool isImmersiveModeEnabled() const { return immersiveMode; } // Vérifie si le mode immersif est activé
    void toggleImmersiveMode();                                   // Bascule le mode immersif

    bool isCylinderVisible() const { return cylinderVisible; }              // Vérifie si le cylindre est visible
    void setCylinderVisible(bool visible) { cylinderVisible = visible; }    // Définit la visibilité du cylindre
    void toggleCylinderVisibility() { cylinderVisible = !cylinderVisible; } // Bascule la visibilité du cylindre

    bool isProjectileSpawningPaused() const { return projectileSpawningPaused; }              // Vérifie si le lancement des projectiles est en pause
    void setProjectileSpawningPaused(bool paused) { projectileSpawningPaused = paused; }      // Met en pause le lancement des projectiles
    void toggleProjectileSpawning() { projectileSpawningPaused = !projectileSpawningPaused; } // Bascule la pause du lancement des projectiles

    int getLaunchInterval() const { return launchInterval; }            // Récupère l'intervalle de lancement
    void setLaunchInterval(int interval) { launchInterval = interval; } // Définit l'intervalle de lancement

    // Environnement du jeu
    QVector3D getTargetPosition() const { return targetPosition; }         // Récupère la position de la cible
    void setTargetPosition(const QVector3D &pos) { targetPosition = pos; } // Définit la position de la cible

    QVector3D getSpawnPosition() const { return spawnPosition; }         // Récupère la position de spawn des projectiles
    void setSpawnPosition(const QVector3D &pos) { spawnPosition = pos; } // Définit la position de spawn des projectiles

signals:
    void scoreChanged(int newScore, int highScore);                          // Signal émis lorsque le score change
    void gameReset();                                                        // Signal émis lorsque la partie est réinitialisée
    void immersiveModeChanged(bool enabled);                                 // Signal émis lorsque le mode immersif change
    void projectileCut(const QVector3D &cutPos, const QVector3D &cutNormal); // Signal émis lorsqu'un projectile est coupé

private:
    // Variables d'état du jeu
    int score;     // Score actuel
    int highScore; // Meilleur score

    // Liste des projectiles en jeu
    QList<Projectile> projectiles;

    // Paramètres du jeu
    bool immersiveMode;            // Mode immersif activé/désactivé
    bool cylinderVisible;          // Visibilité du cylindre
    bool projectileSpawningPaused; // Pause du lancement des projectiles
    int launchInterval;            // Intervalle entre les lancements

    // Positions importantes
    QVector3D targetPosition; // Position de la cible
    QVector3D spawnPosition;  // Position de spawn des projectiles

    // Propriétés du disque de collision
    QVector3D diskPosition;  // Position du disque
    QVector3D diskNormal;    // Normale du disque
    float diskRadius = 0.2f; // Rayon du disque

    // Méthodes utilitaires privées
    void updateProjectileState(Projectile &p, float deltaTime);           // Met à jour l'état d'un projectile
    bool isProjectileOutOfBounds(const Projectile &p) const;              // Vérifie si un projectile est hors limites
    void checkDiskCollision(Projectile &p, const QVector3D &oldPosition); // Vérifie la collision avec le disque
};

#endif // GAMEMODEL_H
