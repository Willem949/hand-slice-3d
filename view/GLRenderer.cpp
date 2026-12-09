#include "../view/GLRenderer.h"
#include <QDir>
#include <QDebug>
#include <QtMath>
#include <QImage>
#include <QPixmap>
#include <OpenGL/glu.h>
#include <opencv2/opencv.hpp>
#include <QRandomGenerator>

GLRenderer::GLRenderer(QWidget *parent)
    : QOpenGLWidget(parent),
      gameModel(nullptr),
      playerModel(nullptr),
      projectileRenderer(nullptr),
      environmentRenderer(nullptr),
      // handDetector n'est plus géré ici mais par GameController
      cylinderRadius(1.0f),
      animationTime(0.0f),
      showingProjectileTest(false),
      isMousePressed(false),
      videoOutputLabel(nullptr),
      gameController(nullptr)
{
    // Initialiser les positions cible et de spawn
    targetPosition = QVector3D(0.0f, 1.0f, -1.0f);
    spawnPosition = QVector3D(0.0f, 0.1f, 9.0f);

    // Les renderers spécialisés seront créés dans initializeGL
    // car ils nécessitent un contexte OpenGL actif

    // Configurer le timer d'animation (60 FPS)
    connect(&animationTimer, &QTimer::timeout, this, &GLRenderer::updateAnimation);
    animationTimer.start(16); // ~60 FPS

    // Configurer le timer pour la détection de main (30 FPS)
    connect(&handDetectionTimer, &QTimer::timeout, this, &GLRenderer::processNextHandFrame);

    // Activer le suivi de la souris pour le mode caméra libre
    setMouseTracking(true);

    // Activer le focus clavier
    setFocusPolicy(Qt::StrongFocus);
}

GLRenderer::~GLRenderer()
{
    // Supprimer les renderers spécialisés
    if (projectileRenderer) delete projectileRenderer;
    if (environmentRenderer) delete environmentRenderer;
    // handDetector est maintenant géré par GameController
}

void GLRenderer::setGameModel(GameModel* model)
{
    gameModel = model;
    
    // Ne pas connecter le timer ici, laisser le GameController gérer le lancement des projectiles
    // connect(&launchTimer, &QTimer::timeout, this, &GLRenderer::launchProjectile);
    // launchTimer.start(gameModel->getLaunchInterval());
    
    // Connecter le signal de changement de mode immersif aux renderers
    if (gameModel) {
        connect(gameModel, &GameModel::immersiveModeChanged, this, &GLRenderer::updateImmersiveMode);
    }
}

void GLRenderer::setPlayerModel(PlayerModel* model)
{
    playerModel = model;
}

void GLRenderer::setVideoOutputLabel(QLabel* label)
{
    videoOutputLabel = label;
}

void GLRenderer::setGameController(GameController* controller)
{
    gameController = controller;
}

void GLRenderer::initializeGL()
{
    initializeOpenGLFunctions();
    
    // Activer les tests de profondeur et le blending
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Permettre aux fragments semi-transparents d'utiliser le depth buffer
    glDepthMask(GL_TRUE);

    // Créer et initialiser les renderers spécialisés maintenant que le contexte OpenGL est actif
    projectileRenderer = new ProjectileRenderer(this);
    projectileRenderer->initialize();
    
    environmentRenderer = new EnvironmentRenderer(this);
    environmentRenderer->initialize();

    // Ne pas initialiser la détection de main ici
    // Cela est géré par GameController pour éviter les doublons
    // initializeHandDetection();
    qDebug() << "GLRenderer: initializeGL terminée, la détection de main sera gérée par GameController";
}

void GLRenderer::initializeHandDetection()
{
    // Ne pas créer de détecteur de main ici - c'est géré par GameController
    qDebug() << "GLRenderer::initializeHandDetection - Déléguée à GameController";
    
    // Le handController sera connecté via MainWindow
    // Les signaux seront correctement routés depuis le HandController de GameController
}

void GLRenderer::processNextHandFrame()
{
    // Cette méthode est désormais gérée par GameController
    // On garde cette fonction pour la compatibilité avec l'interface
    if (gameController) {
        gameController->processNextHandFrame();
    } else {
        qDebug() << "GLRenderer::processNextHandFrame - gameController non défini";
    }
}

// La fonction toggleHandDetection a été déléguée à InputController 
// et GameController pour éviter les conflits de gestion
//void GLRenderer::toggleHandDetection()
//{
//    // Cette fonction est conservée pour compatibilité mais ne fait plus rien
//    // Utilisez GameController::toggleHandDetection() à la place
//    qDebug() << "GLRenderer::toggleHandDetection - fonction déléguée à GameController";
//}


void GLRenderer::updateHandFromDetection(QPointF normalizedPos)
{
    // Cette méthode est maintenant principalement gérée par GameController
    // On garde cette fonction pour la compatibilité de l'interface
    if (gameController) {
        gameController->updateHandFromDetection(normalizedPos);
    } else if (playerModel && playerModel->getHandControlMode() == VIDEO_DETECTION) {
        // Code de secours si gameController n'est pas disponible
        // Mapper la position normalisée (0.0-1.0) à la position de la main
        float handAngle = M_PI / 4 + normalizedPos.x() * (M_PI / 2);
        float handHeight = (1.0f - normalizedPos.y()) * 1.0f + 0.5f;
        
        // Mettre à jour le modèle du joueur
        playerModel->setHandAngle(handAngle);
        playerModel->setHandHeight(handHeight);
    }
}

void GLRenderer::keyPressEvent(QKeyEvent *event)
{
    // Émettre le signal keyPressed pour que le InputController puisse traiter l'événement
    emit keyPressed(event);

    // Quitter le jeu avec la touche 'Q'
    if (event->key() == Qt::Key_Q) {
        qDebug() << "Quitter demandé par l'utilisateur";
        // Fermer la fenêtre parente, ce qui terminera l'application
        if (QWidget *topParent = window())
            topParent->close();
        return;
    }

    // Activer/désactiver le mode test de projectile avec la touche 'D'
    if (event->key() == Qt::Key_D) {
        showingProjectileTest = !showingProjectileTest;
        if (showingProjectileTest) {
            // Configurer le timer de test (un seul tir)
            QTimer::singleShot(100, this, SLOT(showProjectileTest()));

            // Mettre en pause le lancement de projectiles en mode test
            if (!gameModel->isProjectileSpawningPaused()) {
                gameModel->setProjectileSpawningPaused(true);
                launchTimer.stop();
            }
            qDebug() << "Affichage du test de projectiles activé";
        } else {
            // Reprendre le lancement de projectiles s'il n'était pas en pause avant
            if (!gameModel->isProjectileSpawningPaused()) {
                gameModel->setProjectileSpawningPaused(false);
                launchTimer.start(gameModel->getLaunchInterval());
            }
            qDebug() << "Affichage du test de projectiles désactivé";
        }
        update();
        return;
    }

    // Changer le mode de caméra
    if (event->key() == Qt::Key_C && playerModel) {
        // Rotation à travers les trois modes de caméra
        CameraMode currentMode = playerModel->getCameraMode();
        
        if (currentMode == THIRD_PERSON_ORBIT)
            playerModel->setCameraMode(FIRST_PERSON);
        else if (currentMode == FIRST_PERSON)
            playerModel->setCameraMode(FREE_CAMERA);
        else
            playerModel->setCameraMode(THIRD_PERSON_ORBIT);

        qDebug() << "Mode caméra:" <<
            (playerModel->getCameraMode() == FIRST_PERSON ? "Première Personne" :
                 (playerModel->getCameraMode() == THIRD_PERSON_ORBIT ? "Orbite Troisième Personne" : "Caméra Libre"));
        update();
        return;
    }

    // Contrôles de la caméra libre - disponibles en mode test et normal
    if (playerModel && playerModel->getCameraMode() == FREE_CAMERA) {
        float moveSpeed = 0.1f;

        // Calculer les vecteurs de mouvement en fonction de l'orientation de la caméra
        float yawRad = qDegreesToRadians(playerModel->getFreeCameraYaw());
        float pitchRad = qDegreesToRadians(playerModel->getFreeCameraPitch());

        QVector3D forward(
            cos(yawRad) * cos(pitchRad),
            sin(pitchRad),
            sin(yawRad) * cos(pitchRad)
            );
        forward.normalize();

        QVector3D right = QVector3D::crossProduct(forward, QVector3D(0.0f, 1.0f, 0.0f)).normalized();
        QVector3D up = QVector3D::crossProduct(right, forward).normalized();

        // Se déplacer en avant/arrière avec W/S ou Haut/Bas
        if (event->key() == Qt::Key_W || event->key() == Qt::Key_Up) {
            QVector3D newPos = playerModel->getFreeCameraPosition() + forward * moveSpeed;
            playerModel->setFreeCameraPosition(newPos);
            update();
            return;
        }
        else if (event->key() == Qt::Key_S || event->key() == Qt::Key_Down) {
            QVector3D newPos = playerModel->getFreeCameraPosition() - forward * moveSpeed;
            playerModel->setFreeCameraPosition(newPos);
            update();
            return;
        }
        else if (event->key() == Qt::Key_A || event->key() == Qt::Key_Left) {
            QVector3D newPos = playerModel->getFreeCameraPosition() - right * moveSpeed;
            playerModel->setFreeCameraPosition(newPos);
            update();
            return;
        }
        else if (event->key() == Qt::Key_D || event->key() == Qt::Key_Right) {
            QVector3D newPos = playerModel->getFreeCameraPosition() + right * moveSpeed;
            playerModel->setFreeCameraPosition(newPos);
            update();
            return;
        }
        else if (event->key() == Qt::Key_E) {
            QVector3D newPos = playerModel->getFreeCameraPosition() + up * moveSpeed;
            playerModel->setFreeCameraPosition(newPos);
            update();
            return;
        }
        else if (event->key() == Qt::Key_Q) {
            QVector3D newPos = playerModel->getFreeCameraPosition() - up * moveSpeed;
            playerModel->setFreeCameraPosition(newPos);
            update();
            return;
        }
    }

    // Si en mode test, gérer les contrôles spéciaux du mode test, mais ignorer le reste
    if (showingProjectileTest) {
        return;
    }

    // À partir d'ici, gérer uniquement les contrôles du mode normal
    // Les touches M, H et V sont gérées par InputController

    // Augmenter la fréquence de lancement des projectiles avec la touche 'U'
    if (event->key() == Qt::Key_U && gameModel) {
        int currentInterval = gameModel->getLaunchInterval();
        int newInterval = std::max(100, currentInterval - 100); // Minimum 100ms
        gameModel->setLaunchInterval(newInterval);
        if (!gameModel->isProjectileSpawningPaused()) {
            launchTimer.start(newInterval);
        }
        qDebug() << "Intervalle de lancement de projectiles réduit à:" << newInterval << "ms";
    }

    // Diminuer la fréquence de lancement des projectiles avec la touche 'I'
    else if (event->key() == Qt::Key_I && gameModel) {
        int currentInterval = gameModel->getLaunchInterval();
        int newInterval = currentInterval + 100;
        gameModel->setLaunchInterval(newInterval);
        if (!gameModel->isProjectileSpawningPaused()) {
            launchTimer.start(newInterval);
        }
        qDebug() << "Intervalle de lancement de projectiles augmenté à:" << newInterval << "ms";
    }

    // Activer/désactiver le lancement de projectiles avec la touche 'P'
    else if (event->key() == Qt::Key_P && gameModel) {
        // Déléguer la gestion du timer de projectile au GameController
        if (gameController) {
            gameController->toggleProjectileSpawning();
        }
    }

    // Lancer un projectile de test avec la touche 'T'
    else if (event->key() == Qt::Key_T) {
        launchTestProjectile();
        qDebug() << "Projectile de test lancé";
    }

    // Réinitialiser le jeu avec la touche 'R'
    else if (event->key() == Qt::Key_R && gameModel) {
        gameModel->resetGame();
        qDebug() << "Jeu réinitialisé";
    }

    // Traiter seulement le mouvement de la main avec le clavier en mode contrôle clavier
    if (playerModel && playerModel->getHandControlMode() == KEYBOARD_CONTROL) {
        // Les contrôles de mouvement de main sont pertinents uniquement si on n'est pas en mode caméra libre
        if (playerModel->getCameraMode() != FREE_CAMERA) {
            const float angleStep = 0.1f;
            const float heightStep = 0.1f;
            
            // Déplacer la main autour du cylindre
            if (event->key() == Qt::Key_Left) {
                playerModel->setHandAngle(playerModel->getHandAngle() - angleStep);
                update();
            }
            else if (event->key() == Qt::Key_Right) {
                playerModel->setHandAngle(playerModel->getHandAngle() + angleStep);
                update();
            }
            else if (event->key() == Qt::Key_Up) {
                playerModel->setHandHeight(playerModel->getHandHeight() + heightStep);
                update();
            }
            else if (event->key() == Qt::Key_Down) {
                playerModel->setHandHeight(playerModel->getHandHeight() - heightStep);
                update();
            }
        }
    }

    // Gérer les autres touches
    QOpenGLWidget::keyPressEvent(event);
}

void GLRenderer::mousePressEvent(QMouseEvent *event)
{
    // Autoriser le contrôle de la souris dans les modes normal et test lors de l'utilisation de la caméra libre
    if (playerModel && playerModel->getCameraMode() == FREE_CAMERA) {
        isMousePressed = true;
        lastMousePos = event->pos();
        
        // Émettre le signal mousePressed pour que le InputController puisse traiter l'événement
        emit mousePressed(event, event->pos());
    }
    QOpenGLWidget::mousePressEvent(event);
}

void GLRenderer::mouseReleaseEvent(QMouseEvent *event)
{
    if (playerModel && playerModel->getCameraMode() == FREE_CAMERA) {
        isMousePressed = false;
        
        // Émettre le signal mouseReleased pour que le InputController puisse traiter l'événement
        emit mouseReleased(event);
    }
    QOpenGLWidget::mouseReleaseEvent(event);
}

void GLRenderer::mouseMoveEvent(QMouseEvent *event)
{
    if (playerModel && playerModel->getCameraMode() == FREE_CAMERA && isMousePressed) {
        // Calculer le delta de mouvement de la souris
        QPoint delta = event->pos() - lastMousePos;
        lastMousePos = event->pos();

        // Émettre le signal mouseMoved pour que le InputController puisse traiter l'événement
        emit mouseMoved(event, event->pos());

        // Ajuster la sensibilité
        float sensitivity = 0.2f;

        // Mettre à jour l'orientation de la caméra
        float newYaw = playerModel->getFreeCameraYaw() + delta.x() * sensitivity;
        float newPitch = playerModel->getFreeCameraPitch() - delta.y() * sensitivity;

        // Limiter le pitch pour éviter le gimbal lock
        newPitch = qBound(-89.0f, newPitch, 89.0f);

        // Normaliser le yaw pour rester dans l'intervalle 0-360 degrés
        while (newYaw >= 360.0f) newYaw -= 360.0f;
        while (newYaw < 0.0f) newYaw += 360.0f;

        playerModel->setFreeCameraYaw(newYaw);
        playerModel->setFreeCameraPitch(newPitch);

        update();
    }
    QOpenGLWidget::mouseMoveEvent(event);
}

void GLRenderer::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
    projectionMatrix.setToIdentity();
    projectionMatrix.perspective(45.0f, float(w) / float(h), 0.01f, 100.0f);
}

void GLRenderer::updateAnimation()
{
    // Mettre à jour le temps d'animation
    animationTime += 0.016f; // 16ms en secondes

    if (gameModel) {
        // Mettre à jour l'état des projectiles
        gameModel->updateProjectiles(0.016f);
    }

    // Mettre à jour l'animation du katana
    if (projectileRenderer->isKatanaAnimActive()) {
        projectileRenderer->updateKatanaAnimation(0.016f);
    }

    // Demander un nouveau rendu
    update();
}

void GLRenderer::drawProjectileTestScene()
{
    if (!gameModel || !playerModel) return;
    
    // Configurer la caméra selon le mode actuel
    if (playerModel->getCameraMode() == THIRD_PERSON_ORBIT) {
        // Caméra en orbite spécifique pour l'affichage du test
        float radius = 4.0f;
        float camY = 2.0f;
        float camX = radius * cos(qDegreesToRadians(animationTime * 10.0f));
        float camZ = radius * sin(qDegreesToRadians(animationTime * 10.0f));

        viewMatrix.setToIdentity();
        viewMatrix.lookAt(QVector3D(camX, camY, camZ), QVector3D(0.0f, 1.0f, 0.0f), QVector3D(0.0f, 1.0f, 0.0f));
    }
    else if (playerModel->getCameraMode() == FIRST_PERSON) {
        // Vue à la première personne positionnée devant les projectiles
        viewMatrix.setToIdentity();
        viewMatrix.lookAt(
            QVector3D(0.0f, 1.0f, 3.0f),
            QVector3D(0.0f, 1.0f, 0.0f),
            QVector3D(0.0f, 1.0f, 0.0f)
            );
    }
    else if (playerModel->getCameraMode() == FREE_CAMERA) {
        setupFreeCamera();
    }

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(projectionMatrix.data());
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(viewMatrix.data());

    // Configurer l'éclairage
    environmentRenderer->setupLighting();

    // Dessiner le sol pour le contexte
    environmentRenderer->drawGround();

    // Dessiner tous les types de projectiles sur deux rangées
    float spacing = 1.0f; // Espace entre les projectiles
    float rowSpacing = 0.7f; // Espace entre les rangées
    float radius = 0.1f; // Rayon standard des projectiles

    // Définir les positions en fonction du temps d'animation (pour la rotation)
    float rotAngle = animationTime * 45.0f; // 45 degrés par seconde
    while (rotAngle > 360.0f) rotAngle -= 360.0f;

    // Pour chaque type de projectile
    for (int i = 0; i < NUM_PROJECTILE_TYPES; i++) {
        // Calculer la position X
        float xPos = -2.0f + i * spacing;

        // RANGÉE 1: Projectiles entiers (rangée du haut)
        float yPosTop = 1.3f;
        float zPosTop = 0.0f;

        // Créer un projectile de test pour l'objet entier
        Projectile wholeProjectile;
        wholeProjectile.type = static_cast<ProjectileType>(i);
        wholeProjectile.position = QVector3D(xPos, yPosTop, zPosTop);
        wholeProjectile.state = ACTIVE;
        wholeProjectile.rotationAxis = QVector3D(0.0f, 1.0f, 0.0f); // Rotation autour de l'axe Y
        wholeProjectile.rotationAngle = rotAngle;
        wholeProjectile.rotationSpeed = 45.0f;
        wholeProjectile.passedThroughCylinder = false;

        // Dessiner le projectile entier
        projectileRenderer->drawProjectileByType(wholeProjectile);

        // RANGÉE 2: Projectiles coupés (rangée du bas)
        float yPosBottom = yPosTop - rowSpacing;
        float zPosBottom = 0.0f;

        // Créer un projectile de test pour l'objet coupé
        Projectile cutProjectile;
        cutProjectile.type = static_cast<ProjectileType>(i);
        cutProjectile.position = QVector3D(xPos, yPosBottom, zPosBottom);
        cutProjectile.state = CUT;

        // Configurer les paramètres de coupe
        cutProjectile.cutPosition = QVector3D(xPos, yPosBottom, zPosBottom);
        cutProjectile.cutNormal = QVector3D(0.0f, 0.0f, 1.0f); // Normal du plan de coupe selon Z

        // Configurer la moitié supérieure
        cutProjectile.pieces[0].position = QVector3D(xPos - radius*2.5f, yPosBottom, zPosBottom + radius*0.1f);
        cutProjectile.pieces[0].rotationAxis = QVector3D(0.0f, 1.0f, 0.3f).normalized();
        cutProjectile.pieces[0].rotationAngle = rotAngle;
        cutProjectile.pieces[0].normal = cutProjectile.cutNormal;
        cutProjectile.pieces[0].isUpperHalf = true;

        // Configurer la moitié inférieure
        cutProjectile.pieces[1].position = QVector3D(xPos + radius*2.5f, yPosBottom, zPosBottom - radius*0.1f);
        cutProjectile.pieces[1].rotationAxis = QVector3D(0.0f, 1.0f, -0.3f).normalized();
        cutProjectile.pieces[1].rotationAngle = rotAngle + 45.0f;
        cutProjectile.pieces[1].normal = cutProjectile.cutNormal;
        cutProjectile.pieces[1].isUpperHalf = false;

        // Dessiner le projectile coupé
        projectileRenderer->drawCutProjectileByType(cutProjectile);
    }

    // Dessiner les instructions
    glColor3f(1.0f, 1.0f, 1.0f);

    // Utiliser une position alignée sur la vue pour les instructions en fonction du mode de caméra
    QVector3D textPos;
    if (playerModel->getCameraMode() == FREE_CAMERA) {
        // Pour la caméra libre, calculer une position devant la caméra
        float yawRad = qDegreesToRadians(playerModel->getFreeCameraYaw());
        float pitchRad = qDegreesToRadians(playerModel->getFreeCameraPitch());

        QVector3D forward(
            cos(yawRad) * cos(pitchRad),
            sin(pitchRad),
            sin(yawRad) * cos(pitchRad)
            );

        textPos = playerModel->getFreeCameraPosition() + forward * 3.0f;
    }
    else if (playerModel->getCameraMode() == FIRST_PERSON) {
        // Pour la première personne, positionner le texte en haut de la vue
        textPos = QVector3D(0.0f, 2.0f, 1.5f);
    }
    else {
        // Pour l'orbite à la troisième personne, positionner en haut
        textPos = QVector3D(0.0f, 2.2f, 0.0f);
    }

    // Réinitialiser le masque de profondeur pour un rendu de transparence correct
    glDepthMask(GL_TRUE);
}

void GLRenderer::showProjectileTest()
{
    // S'exécuter uniquement si nous sommes toujours en mode test
    if (!showingProjectileTest) return;

    // Demander un nouveau rendu pour afficher les projectiles de test
    update();

    // Programmer un autre rafraîchissement après un court délai (pour les animations)
    QTimer::singleShot(16, this, SLOT(showProjectileTest()));
}

void GLRenderer::launchProjectile()
{
    if (!gameModel) return;

    // Créer un nouveau projectile avec des caractéristiques aléatoires
    Projectile newProjectile;
    newProjectile.type = static_cast<ProjectileType>(QRandomGenerator::global()->bounded(NUM_PROJECTILE_TYPES));
    newProjectile.position = spawnPosition;
    newProjectile.lifetime = 0.0f;
    newProjectile.state = ACTIVE;
    newProjectile.passedThroughCylinder = false;

    // Initialiser les propriétés de rotation
    float rx = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    float ry = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    float rz = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    newProjectile.rotationAxis = QVector3D(rx, ry, rz).normalized();
    newProjectile.rotationAngle = 0.0f;
    newProjectile.rotationSpeed = 180.0f + QRandomGenerator::global()->generateDouble() * 180.0f;

    // Ajouter de l'aléatoire à la position de spawn
    float randX = (QRandomGenerator::global()->generateDouble() * 2.0 - 1.0) * 1.0f; // -1.0 à 1.0
    float randZ = (QRandomGenerator::global()->generateDouble() * 1.0 - 0.5) * 1.0f; // -0.5 à 0.5
    newProjectile.position.setX(spawnPosition.x() + randX);
    newProjectile.position.setZ(spawnPosition.z() + randZ);

    // Calculer un point cible dans la plage du quart de cylindre
    float targetAngle = M_PI/4 + QRandomGenerator::global()->generateDouble() * (M_PI/2);
    float targetHeight = 0.5f + QRandomGenerator::global()->generateDouble() * 1.0f; // Entre 0.5f et 1.5f

    // Calculer le point cible sur le cylindre, ajusté pour le cylindre à z=-1
    float targetX = cylinderRadius * cos(targetAngle);
    float targetZ = cylinderRadius * sin(targetAngle) - 1.0f;
    QVector3D targetOnCylinder(targetX, targetHeight, targetZ);

    // Calculer le temps de vol - utiliser un temps plus court pour une trajectoire plus plate
    float time = 0.9f + QRandomGenerator::global()->generateDouble() * 0.3f; // 0.9 à 1.2 secondes

    // Calculer la vitesse nécessaire pour atteindre la cible
    QVector3D toTarget = targetOnCylinder - newProjectile.position;

    // Composantes horizontales (constantes)
    float vx = toTarget.x() / time;
    float vz = toTarget.z() / time;

    // Composante verticale avec arc réduit mais tenant compte de la gravité
    float vy = (targetOnCylinder.y() - newProjectile.position.y() + 0.5f * 9.8f * time * time) / time;

    // Appliquer un vecteur direct avec un léger ajustement vertical
    newProjectile.velocity = QVector3D(vx, vy, vz);

    // Ajouter le projectile au modèle
    gameModel->addProjectile(newProjectile);

    qDebug() << "Nouveau projectile lancé depuis:" << newProjectile.position
             << "ciblant le cylindre à l'angle:" << targetAngle * 180.0f / M_PI << "degrés"
             << "hauteur:" << targetHeight
             << "avec vitesse:" << newProjectile.velocity;
}

void GLRenderer::launchTestProjectile()
{
    if (!gameModel || !playerModel) return;

    // Créer un nouveau projectile visant directement le disque
    Projectile newProjectile;
    
    // Choisir aléatoirement un type de projectile
    newProjectile.type = static_cast<ProjectileType>(QRandomGenerator::global()->bounded(NUM_PROJECTILE_TYPES));

    // Position de départ avec variation aléatoire
    float randomX = QRandomGenerator::global()->generateDouble() * 1.0f - 0.5f; // -0.5 à 0.5
    float randomY = QRandomGenerator::global()->generateDouble() * 0.5f; // 0 à 0.5
    float randomZ = QRandomGenerator::global()->generateDouble() * 1.0f - 0.5f; // -0.5 à 0.5

    newProjectile.position = QVector3D(randomX, 1.0f + randomY, 1.0f + randomZ);
    newProjectile.lifetime = 0.0f;
    newProjectile.state = ACTIVE;
    newProjectile.passedThroughCylinder = false;

    // Initialiser les propriétés de rotation
    float rx = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    float ry = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    float rz = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    newProjectile.rotationAxis = QVector3D(rx, ry, rz).normalized();
    newProjectile.rotationAngle = 0.0f;
    newProjectile.rotationSpeed = 360.0f + QRandomGenerator::global()->generateDouble() * 180.0f;

    // Calculer la position du disque
    float x = cylinderRadius * cos(playerModel->getHandAngle());
    float z = cylinderRadius * sin(playerModel->getHandAngle()) - 1.0f;
    QVector3D diskCenter(x, playerModel->getHandHeight(), z);

    // Ajouter une variation de ciblage plus petite pour une meilleure précision
    float targetVariationX = QRandomGenerator::global()->generateDouble() * 0.05f - 0.025f;
    float targetVariationY = QRandomGenerator::global()->generateDouble() * 0.05f - 0.025f;
    QVector3D targetPoint = diskCenter + QVector3D(targetVariationX, targetVariationY, 0);

    // Calculer la vitesse pour un coup direct en utilisant une trajectoire plus plate
    QVector3D toTarget = targetPoint - newProjectile.position;
    float distance = toTarget.length();

    // Calculer le temps de vol en fonction de la distance - plus rapide pour une trajectoire plus plate
    float time = distance / 7.0f;

    // Utiliser un calcul de vecteur direct avec compensation minimale de gravité
    QVector3D direction = toTarget.normalized();
    float speed = 7.0f; // Vitesse plus rapide pour un chemin plus direct

    // Appliquer une compensation de gravité uniquement selon les besoins pour le temps de vol plus court
    float gravityCompensation = 0.5f * 9.8f * time;

    // Construire le vecteur de vitesse avec un ajustement vertical minimal
    float vx = direction.x() * speed;
    float vz = direction.z() * speed;
    float vy = direction.y() * speed + gravityCompensation;

    newProjectile.velocity = QVector3D(vx, vy, vz);

    // Ajouter le projectile au modèle
    gameModel->addProjectile(newProjectile);

    qDebug() << "Projectile de test lancé depuis:" << newProjectile.position
             << "ciblant le disque à:" << targetPoint
             << "avec vitesse:" << newProjectile.velocity
             << "temps de vol:" << time << "secondes"
             << "type:" << newProjectile.type;
}

void GLRenderer::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Si en mode test de projectile, dessiner la scène de test au lieu de la scène normale
    if (showingProjectileTest) {
        drawProjectileTestScene();
        return;
    }

    if (!gameModel || !playerModel) return;

    // Configurer la caméra en fonction du mode actuel
    if (playerModel->getCameraMode() == THIRD_PERSON_ORBIT) {
        setupThirdPersonCamera();
    } else if (playerModel->getCameraMode() == FIRST_PERSON) {
        setupFirstPersonCamera();
    } else if (playerModel->getCameraMode() == FREE_CAMERA) {
        setupFreeCamera();
    }

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(projectionMatrix.data());
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(viewMatrix.data());

    // Configurer l'éclairage si en mode immersif
    environmentRenderer->setupLighting();

    // Dessiner le ciel si en mode immersif
    if (gameModel->isImmersiveMode()) {
        environmentRenderer->drawSkybox();
    }

    // --- Étape 1: Rendu des objets opaques ---
    environmentRenderer->drawGround();
    environmentRenderer->drawWalls();

    // Dessiner le cylindre du joueur uniquement en mode troisième personne
    if (playerModel->getCameraMode() == THIRD_PERSON_ORBIT) {
        environmentRenderer->drawPlayer(
            playerModel->getPlayerPosition(),
            playerModel->getPlayerHeight(),
            playerModel->getPlayerRadius(),
            playerModel->getPlayerRotation()
        );
    }

    // Dessiner tous les projectiles actifs et coupés
    const QList<Projectile>& projectiles = gameModel->getProjectiles();
    for (const Projectile& p : projectiles) {
        if (p.state == ACTIVE) {
            projectileRenderer->drawProjectileByType(p);
        } else if (p.state == CUT) {
            projectileRenderer->drawCutProjectileByType(p);
        }
    }

    // --- Étape 2: Rendu des objets transparents ---
    // Configurer le depth buffer pour la transparence
    glDepthMask(GL_FALSE);

    // Activer le blending pour une transparence correcte
    glEnable(GL_BLEND);

    // Utiliser la fonction de blending améliorée pour les objets de type verre en mode immersif
    if (gameModel->isImmersiveMode()) {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    } else {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    // Dessiner uniquement le cylindre, les trajectoires et la zone de spawn s'ils sont visibles
    if (gameModel->isCylinderVisible()) {
        environmentRenderer->drawCylinder(1.0f, 1.0f, 32);
        environmentRenderer->drawProjectileTrajectories(projectiles);
        environmentRenderer->drawTrajectoryIntersections(projectiles, cylinderRadius);
        environmentRenderer->drawSpawnZone(spawnPosition);
    }

    // Dessiner la main virtuelle
    drawVirtualHand();

    // Réactiver l'écriture dans le depth buffer
    glDepthMask(GL_TRUE);

    // Dessiner l'animation du katana si active
    if (projectileRenderer->isKatanaAnimActive()) {
        // Désactiver le test de profondeur pour s'assurer que le katana est visible
        glDisable(GL_DEPTH_TEST);
        projectileRenderer->drawKatana(projectileRenderer->getKatanaAnimation());
        glEnable(GL_DEPTH_TEST);
    }
}

void GLRenderer::setupThirdPersonCamera()
{
    // Caméra tournant autour de la scène (orbite)
    float radius = 1.8f;
    float camX = radius * cos(qDegreesToRadians(playerModel->getCameraAngle()));
    float camZ = radius * sin(qDegreesToRadians(playerModel->getCameraAngle()));

    viewMatrix.setToIdentity();
    viewMatrix.lookAt(QVector3D(camX, 1.0f, camZ), QVector3D(0.0f, 1.0f, 0.0f), QVector3D(0.0f, 1.0f, 0.0f));
}

void GLRenderer::setupFirstPersonCamera()
{
    // Caméra à la première personne du point de vue du joueur
    QVector3D eyePosition(
        playerModel->getPlayerPosition().x(),
        playerModel->getPlayerPosition().y() + playerModel->getPlayerHeight() * 0.9f,
        playerModel->getPlayerPosition().z() + 1.0f
    );

    // Calculer où le joueur regarde
    float lookAngle = qDegreesToRadians(playerModel->getPlayerRotation());
    QVector3D lookDirection(
        sin(lookAngle),
        0.0f,
        cos(lookAngle)
    );

    // Calculer la position vers laquelle regarder (devant le joueur)
    QVector3D lookAtPosition = eyePosition + lookDirection;

    // Configurer la matrice de vue pour la perspective à la première personne
    viewMatrix.setToIdentity();
    viewMatrix.lookAt(eyePosition, lookAtPosition, QVector3D(0.0f, 1.0f, 0.0f));
}

void GLRenderer::setupFreeCamera()
{
    // Calculer la direction de regard basée sur le yaw et le pitch
    float yawRad = qDegreesToRadians(playerModel->getFreeCameraYaw());
    float pitchRad = qDegreesToRadians(playerModel->getFreeCameraPitch());

    QVector3D lookDirection(
        cos(yawRad) * cos(pitchRad),
        sin(pitchRad),
        sin(yawRad) * cos(pitchRad)
    );

    // Calculer la position vers laquelle regarder
    QVector3D lookAtPosition = playerModel->getFreeCameraPosition() + lookDirection;

    // Configurer la matrice de vue pour la perspective de caméra libre
    viewMatrix.setToIdentity();
    viewMatrix.lookAt(playerModel->getFreeCameraPosition(), lookAtPosition, QVector3D(0.0f, 1.0f, 0.0f));
}

void GLRenderer::drawVirtualHand()
{
    if (!playerModel || !gameModel) return;
    
    int segments = 32;

    // Appliquer une apparence différente selon le mode immersif
    if (gameModel && gameModel->isImmersiveMode()) {
        // Apparence de type verre avec teinte rouge pour le disque
        glColor4f(1.0f, 0.1f, 0.1f, 0.3f); // Rouge avec transparence

        // Définir les propriétés du matériau pour le disque de type verre
        GLfloat matAmbient[] = { 0.3f, 0.0f, 0.0f, 0.3f };
        GLfloat matDiffuse[] = { 0.6f, 0.1f, 0.1f, 0.3f };
        GLfloat matSpecular[] = { 1.0f, 0.7f, 0.7f, 0.3f }; // Spéculaire élevé
        GLfloat matShininess[] = { 120.0f }; // Brillance très élevée pour des reflets nets

        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShininess);
    } else {
        // Apparence originale pour le mode non-immersif
        glColor4f(1.0f, 0.0f, 0.0f, 0.2f);
    }

    // Calculer la position sur la surface du cylindre, ajustée pour le cylindre à z=-1
    float x = cylinderRadius * cos(playerModel->getHandAngle());
    float z = cylinderRadius * sin(playerModel->getHandAngle()) - 1.0f;
    float y = playerModel->getHandHeight();

    // Calculer la normale du disque (pointant vers l'extérieur du cylindre)
    QVector3D diskNormal(-sin(playerModel->getHandAngle()), 0, cos(playerModel->getHandAngle()));
    diskNormal.normalize();

    // Mettre à jour la position et l'orientation du disque dans le GameModel pour la détection de collision
    QVector3D diskPosition(x, y, z);
    gameModel->setDiskPosition(diskPosition);
    gameModel->setDiskNormal(diskNormal);
    gameModel->setDiskRadius(0.2f); // Le rayon du disque utilisé pour le rendu

    glPushMatrix();
    glTranslatef(x, y, z);

    // Faire pivoter le disque pour qu'il soit tangent à la surface du cylindre
    float rotationDegrees = -playerModel->getHandAngle() * 180.0f / M_PI - 90.0f;
    glRotatef(rotationDegrees, 0.0f, 1.0f, 0.0f);

    // Maintenant dessiner le disque perpendiculaire à la normale
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, 0.0f); // Centre du disque
    for (int i = 0; i <= segments; ++i) {
        float angle = i * (2.0f * M_PI / segments);
        glVertex3f(0.2f * cos(angle), 0.2f * sin(angle), 0.0f);
    }
    glEnd();
    glPopMatrix();

    // Mettre à jour la position cible pour qu'elle corresponde à la position de la main
    targetPosition = QVector3D(x, y, z);
}

bool GLRenderer::calculateCylinderIntersection(const QVector3D& rayStart, const QVector3D& rayDirection,
                                            QVector3D& intersection, float& intersectionAngle)
{
    // Ajuster le début du rayon pour tenir compte du décalage du cylindre à z=-1
    QVector3D adjustedStart = rayStart;
    adjustedStart.setZ(adjustedStart.z() + 1.0f);

    // Calcul d'intersection rayon-cylindre
    // Pour un rayon p(t) = rayStart + t * rayDirection
    // et un cylindre x² + z² = r²
    // Nous résolvons t où le rayon intersecte le cylindre

    // Nous nous intéressons uniquement aux composantes x et z pour l'intersection avec le cylindre
    float a = rayDirection.x() * rayDirection.x() + rayDirection.z() * rayDirection.z();

    // Si la direction du rayon est presque parallèle à l'axe y, il ne touchera pas le cylindre
    if (a < 0.00001f)
        return false;

    float b = 2.0f * (adjustedStart.x() * rayDirection.x() + adjustedStart.z() * rayDirection.z());
    float c = adjustedStart.x() * adjustedStart.x() + adjustedStart.z() * adjustedStart.z() - cylinderRadius * cylinderRadius;

    // Calculer le discriminant
    float discriminant = b * b - 4.0f * a * c;

    if (discriminant < 0.0f)
        return false; // Pas d'intersection

    // Trouver les deux solutions (intersections)
    float sqrtDiscriminant = sqrt(discriminant);
    float t1 = (-b + sqrtDiscriminant) / (2.0f * a);
    float t2 = (-b - sqrtDiscriminant) / (2.0f * a);

    // Sélectionner l'intersection positive la plus proche
    float t;
    if (t1 > 0.0f && t2 > 0.0f)
        t = qMin(t1, t2);
    else if (t1 > 0.0f)
        t = t1;
    else if (t2 > 0.0f)
        t = t2;
    else
        return false; // Les deux intersections sont derrière le rayon

    // Tenir compte du rayon du projectile (0.1f) dans les calculs
    float projectileRadius = 0.1f;

    // Calculer le point d'intersection
    QVector3D intersectionPoint = rayStart + t * rayDirection;

    // D'abord vérifier si l'intersection est à une distance raisonnable
    // (ni trop proche, ni trop loin, en fonction de la position actuelle)
    if (t < 0.0f || t > 100.0f)
        return false;

    // Calculer l'angle sur le cylindre (dans le plan xz)
    // D'abord ajuster pour le décalage du cylindre
    float x = intersectionPoint.x();
    float z = intersectionPoint.z() + 1.0f;

    // Calculer l'angle d'intersection autour du cylindre
    intersectionAngle = atan2(z, x);

    // Vérifier s'il est dans le quart visible du cylindre (entre PI/4 et 3*PI/4)
    // Ajouter une petite marge (0.05 radians ~= 3 degrés) pour éviter les cas limites
    if (intersectionAngle < M_PI/4 - 0.05f || intersectionAngle > 3*M_PI/4 + 0.05f)
        return false;

    // Vérifier s'il est dans la plage de hauteur du cylindre (avec la marge du rayon du projectile)
    if (intersectionPoint.y() < 0.5f - projectileRadius || intersectionPoint.y() > 1.5f + projectileRadius)
        return false;

    // Définir le point d'intersection à retourner
    intersection = intersectionPoint;
    return true;
}

void GLRenderer::cutProjectile(Projectile& p, const QVector3D& cutPos, const QVector3D& cutNormal)
{
    // Démarrer l'animation du katana avant de couper le projectile
    projectileRenderer->startKatanaAnimation(cutPos, cutNormal);
    
    // Mettre à jour l'état du projectile dans le modèle en utilisant la position pour l'identification
    // au lieu de indexOf, qui nécessiterait un opérateur == pour Projectile
    int projectileIndex = -1;
    const QList<Projectile>& projectiles = gameModel->getProjectiles();
    for (int i = 0; i < projectiles.size(); i++) {
        // Comparer les positions pour identifier le bon projectile
        if (projectiles[i].position == p.position && projectiles[i].state == p.state) {
            projectileIndex = i;
            break;
        }
    }
    
    if (projectileIndex >= 0) {
        gameModel->cutProjectile(projectileIndex, cutPos, cutNormal);
        
        // Émettre un signal pour indiquer que l'animation du katana a commencé
        emit katanaAnimationStarted(cutPos, cutNormal);
    }
}

void GLRenderer::playKatanaAnimation()
{
    // Implémentation de la méthode pour jouer l'animation du katana
    if (projectileRenderer) {
        QVector3D defaultPosition(0.0f, 1.0f, -1.0f); // Position par défaut au centre
        QVector3D defaultNormal(0.0f, 0.0f, 1.0f);    // Normal orientée vers l'avant
        projectileRenderer->startKatanaAnimation(defaultPosition, defaultNormal);
    }
}

void GLRenderer::updateVideoDisplay(const cv::Mat& frame) {
    if (videoOutputLabel && playerModel) {
        // Vérifier que la frame est valide et que nous sommes en mode VIDEO_DETECTION
        if (!frame.empty() && playerModel->getHandControlMode() == VIDEO_DETECTION) {
            // Convertir l'image OpenCV en QImage
            QImage img(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_BGR888);
            
            // Afficher l'image dans le QLabel
            videoOutputLabel->setPixmap(QPixmap::fromImage(img).scaled(
                videoOutputLabel->width(), 
                videoOutputLabel->height(),
                Qt::KeepAspectRatio));

            // S'assurer que le label est visible et au premier plan
            videoOutputLabel->setVisible(true);
            videoOutputLabel->raise();
            
            // Forcer la mise à jour immédiate du label
            videoOutputLabel->update();
            
            qDebug() << "Frame vidéo mise à jour dans le label. Dimension:" << frame.cols << "x" << frame.rows 
                     << "Label visible:" << videoOutputLabel->isVisible();
        } else if (frame.empty()) {
            qDebug() << "La frame vidéo est vide!";
        }
    } else if (!videoOutputLabel) {
        qDebug() << "ERREUR: videoOutputLabel est nullptr dans updateVideoDisplay";
    }
}

void GLRenderer::updateImmersiveMode(bool enabled)
{
    // Met à jour le mode immersif dans les renderers
    if (projectileRenderer) {
        projectileRenderer->setImmersiveMode(enabled);
    }
    
    if (environmentRenderer) {
        environmentRenderer->setImmersiveMode(enabled);
    }
    
    // Force un rafraîchissement de l'affichage
    update();
    
    qDebug() << "GLRenderer::updateImmersiveMode - Mode immersif:" << (enabled ? "Activé" : "Désactivé");
}
