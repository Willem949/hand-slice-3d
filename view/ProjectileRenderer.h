#ifndef PROJECTILERENDERER_H
#define PROJECTILERENDERER_H

#include <QObject>
#include <QOpenGLFunctions>
#include <QOpenGLTexture>
#include "../model/ProjectileModel.h"

class ProjectileRenderer : public QObject, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit ProjectileRenderer(QObject *parent = nullptr);
    ~ProjectileRenderer();

    // Initialisation
    void initialize();
    void loadTextures();

    // Méthodes de rendu pour différents types de projectiles
    void drawProjectile(const QVector3D& position);
    void drawProjectile(const Projectile& p);
    void drawProjectileByType(const Projectile& p);
    void drawCutProjectile(const Projectile& p);
    void drawCutProjectileByType(const Projectile& p);
    
    // Méthodes de rendu pour les types de projectiles spécifiques
    void drawSpikyApple(const Projectile& p);
    void drawCutSpikyApple(const Projectile& p);
    void drawExplosivePineapple(const Projectile& p);
    void drawCutExplosivePineapple(const Projectile& p);
    void drawSegmentedOrange(const Projectile& p);
    void drawCutSegmentedOrange(const Projectile& p);
    void drawSharpBanana(const Projectile& p);
    void drawCutSharpBanana(const Projectile& p);

    // Rendu de l'animation du katana
    void drawKatana(const KatanaAnimation& anim);
    void startKatanaAnimation(const QVector3D& cutPos, const QVector3D& cutNormal);
    void updateKatanaAnimation(float deltaTime);

    // Accesseurs
    bool isKatanaAnimActive() const { return katanaAnim.active; }
    void setImmersiveMode(bool enabled) { immersiveMode = enabled; }
    const KatanaAnimation& getKatanaAnimation() const { return katanaAnim; }
    
private:
    // Mode d'affichage
    bool immersiveMode;
    
    // Animation du katana
    KatanaAnimation katanaAnim;
    
    // Textures pour les projectiles
    QOpenGLTexture* fruitTexture;
    QOpenGLTexture* slicedTexture;
    
    // Textures pour la pomme
    QOpenGLTexture* appleTexture;
    QOpenGLTexture* appleInsideTexture;
    QOpenGLTexture* appleSpikeTexture;
    QOpenGLTexture* appleStemTexture;
    
    // Textures pour l'ananas
    QOpenGLTexture* pineappleTexture;
    QOpenGLTexture* pineappleInsideTexture;
    QOpenGLTexture* pineappleLeafTexture;
    
    // Textures pour l'orange
    QOpenGLTexture* orangeTexture;
    QOpenGLTexture* orangeInsideTexture;
    
    // Textures pour la banane
    QOpenGLTexture* bananaTexture;
    QOpenGLTexture* bananaEdgeTexture;
    QOpenGLTexture* bananaInsideTexture;
    
    // Textures pour le katana
    QOpenGLTexture* katanaBladeTexture;
    QOpenGLTexture* katanaGuardTexture;
    QOpenGLTexture* katanaHandleTexture;
};

#endif // PROJECTILERENDERER_H