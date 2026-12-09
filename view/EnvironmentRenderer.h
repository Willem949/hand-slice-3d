#ifndef ENVIRONMENTRENDERER_H
#define ENVIRONMENTRENDERER_H

#include "model/ProjectileModel.h"
#include <QObject>
#include <QOpenGLFunctions>
#include <QOpenGLTexture>
#include <QVector3D>

class EnvironmentRenderer : public QObject, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit EnvironmentRenderer(QObject *parent = nullptr);
    ~EnvironmentRenderer();

    // Initialisation
    void initialize();
    void loadTextures();

    // Méthodes de rendu d'éléments environnementaux
    void drawSkybox();
    void drawGround();
    void drawWalls();
    void drawSpawnZone(const QVector3D& spawnPosition);
    void drawPlayer(const QVector3D& position, float height, float radius, float rotation);
    void drawCylinder(float radius, float height, int segments);
    void drawProjectileTrajectories(const QList<Projectile>& projectiles);
    void drawTrajectoryIntersections(const QList<Projectile>& projectiles, float cylinderRadius);
    
    // Configuration de l'éclairage
    void setupLighting();
    
    // Accesseurs et mutateurs
    void setImmersiveMode(bool enabled) { immersiveMode = enabled; }
    bool isImmersiveMode() const { return immersiveMode; }

private:
    // Mode d'affichage
    bool immersiveMode;
    
    // Textures d'environnement
    QOpenGLTexture* groundTexture;
    QOpenGLTexture* wallTexture;
    QOpenGLTexture* skyTexture;
    QOpenGLTexture* spawnTexture;
};

#endif // ENVIRONMENTRENDERER_H
