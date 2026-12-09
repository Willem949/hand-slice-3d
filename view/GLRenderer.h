#ifndef GLRENDERER_H
#define GLRENDERER_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QMatrix4x4>
#include <QTimer>
#include <QLabel>
#include <QMouseEvent>

#include "../model/GameModel.h"
#include "../model/PlayerModel.h"
#include "../model/ProjectileModel.h"
#include "../view/ProjectileRenderer.h"
#include "../view/EnvironmentRenderer.h"
#include "../backup/detecthand.h"
#include "../controller/GameController.h"

class GLRenderer : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit GLRenderer(QWidget *parent = nullptr);
    ~GLRenderer();

    // Initialisation et configuration
    void setGameModel(GameModel* model);
    void setPlayerModel(PlayerModel* model);
    void setVideoOutputLabel(QLabel* label);
    void setGameController(GameController* controller);

    // Gestion de la détection de main
    void processNextHandFrame();
    
    // Lancement de projectiles
    void launchProjectile();
    void launchTestProjectile();
    
    // Animation du katana
    void playKatanaAnimation();
    
    // Traitement des événements vidéo et mode immersif
    void updateVideoDisplay(const cv::Mat& frame);
    void updateImmersiveMode(bool enabled);

signals:
    // Signaux pour les mises à jour du modèle
    void scoreChanged(int newScore, int highScore);
    void gameReset();
    void katanaAnimationStarted(const QVector3D& cutPos, const QVector3D& cutNormal);
    
    // Signaux pour les événements d'entrée
    void keyPressed(QKeyEvent* event);
    void mouseMoved(QMouseEvent* event, const QPoint& widgetPos);
    void mousePressed(QMouseEvent* event, const QPoint& widgetPos);
    void mouseReleased(QMouseEvent* event);

protected:
    // Méthodes OpenGL surchargées
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    // Gestion des événements
    void keyPressEvent(QKeyEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private slots:
    // Slots pour les animations et événements temporels
    void updateAnimation();
    void showProjectileTest();
    void updateHandFromDetection(QPointF normalizedPos);

private:
    // Modèles
    GameModel* gameModel;
    PlayerModel* playerModel;

    // Renderers spécialisés
    ProjectileRenderer* projectileRenderer;
    EnvironmentRenderer* environmentRenderer;

    // On n'utilise plus de détecteur de main interne ici
    // HandDetector* handDetector;
    QTimer handDetectionTimer;  // On garde le timer pour d'autres usages

    // Gestion des projectiles
    QTimer launchTimer;
    float cylinderRadius;

    // Matrices pour le rendu 3D
    QMatrix4x4 projectionMatrix;
    QMatrix4x4 viewMatrix;

    // Tests et débug
    bool showingProjectileTest;
    void drawProjectileTestScene();

    // Animation
    QTimer animationTimer;
    float animationTime;
    
    // État de la souris pour caméra libre
    bool isMousePressed;
    QPoint lastMousePos;

    // Position ciblée pour les projectiles
    QVector3D targetPosition;
    QVector3D spawnPosition;

    // Affichage
    QLabel* videoOutputLabel;

    // Configuration de la caméra
    void setupThirdPersonCamera();
    void setupFirstPersonCamera();
    void setupFreeCamera();
    
    // Collision et logique
    bool calculateCylinderIntersection(const QVector3D& rayStart, const QVector3D& rayDirection,
                                      QVector3D& intersection, float& intersectionAngle);
    void cutProjectile(Projectile& p, const QVector3D& cutPos, const QVector3D& cutNormal);
    
    // Initialisation
    void initializeHandDetection();
    void drawVirtualHand();

    // Contrôleur de jeu
    GameController* gameController;
};

#endif // GLRENDERER_H
