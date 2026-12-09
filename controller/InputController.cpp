#include "../controller/InputController.h"
#include <QDebug>
#include <QtMath>

InputController::InputController(GameModel* gameModel, PlayerModel* playerModel, 
                               GameController* gameController, QObject *parent)
    : QObject(parent),
      gameModel(gameModel),
      playerModel(playerModel),
      gameController(gameController)
{
}

void InputController::handleKeyPress(QKeyEvent *event)
{
    // Touche Q pour quitter le jeu - toujours disponible
    if (event->key() == Qt::Key_Q) {
        handleQuit();
        return;
    }

    // Touche D pour activer/désactiver le mode de test de projectiles - toujours disponible
    if (event->key() == Qt::Key_D) {
        gameModel->toggleProjectileSpawning();
        return;
    }

    // Touche C pour changer le mode de caméra - toujours disponible
    if (event->key() == Qt::Key_C) {
        handleCameraChange();
        return;
    }

    // Touche M pour basculer le mode immersif - toujours disponible
    if (event->key() == Qt::Key_M) {
        handleImmersiveToggle();
        return;
    }

    // Touche H pour basculer la visibilité du cylindre - toujours disponible
    if (event->key() == Qt::Key_H) {
        handleCylinderToggle();
        return;
    }

    // Touche V pour basculer la détection des mains - toujours disponible
    if (event->key() == Qt::Key_V) {
        handleHandDetectionToggle();
        return;
    }

    // Contrôles du mode de caméra libre - prioritaires si en mode caméra libre
    if (playerModel->getCameraMode() == FREE_CAMERA) {
        handleFreeCameraMovement(event->key());
        return;
    }

    // Gestion des déplacements de la main via le clavier
    // Uniquement si en mode de contrôle clavier et pas en caméra libre
    if (playerModel->getHandControlMode() == KEYBOARD_CONTROL && 
        playerModel->getCameraMode() != FREE_CAMERA) {
        handleHandMovement(event->key());
    }
}

void InputController::handleMousePress(QMouseEvent *event, const QPoint& widgetPos)
{
    // Permet le contrôle de la caméra libre avec la souris
    if (playerModel->getCameraMode() == FREE_CAMERA) {
        // Ces méthodes n'existent pas dans PlayerModel, nous devons les ajouter
        // Pour l'instant, commenter ces lignes pour éviter les erreurs
        // playerModel->setMousePressed(true);
        // playerModel->setLastMousePos(widgetPos);
    }
}

void InputController::handleMouseRelease(QMouseEvent *event)
{
    if (playerModel->getCameraMode() == FREE_CAMERA) {
        // Cette méthode n'existe pas dans PlayerModel
        // playerModel->setMousePressed(false);
    }
}

void InputController::handleMouseMove(QMouseEvent *event, const QPoint& widgetPos)
{
    if (playerModel->getCameraMode() == FREE_CAMERA) { // && playerModel->isMousePressed()) {
        // Ces méthodes n'existent pas dans PlayerModel
        // QPoint delta = widgetPos - playerModel->getLastMousePos();
        // playerModel->setLastMousePos(widgetPos);
        
        // Créer un delta temporaire pour la démo
        QPoint delta(event->x() - widgetPos.x(), event->y() - widgetPos.y());

        // Ajuste la sensibilité
        float sensitivity = 0.2f;

        // Mise à jour de l'orientation de la caméra
        float freeCameraYaw = playerModel->getFreeCameraYaw() + delta.x() * sensitivity;
        float freeCameraPitch = playerModel->getFreeCameraPitch() - delta.y() * sensitivity;

        // Limiter l'angle de tangage pour éviter le blocage de cardan
        freeCameraPitch = qBound(-89.0f, freeCameraPitch, 89.0f);

        // Normaliser le lacet pour rester dans les 0-360 degrés
        while (freeCameraYaw >= 360.0f)
            freeCameraYaw -= 360.0f;
        while (freeCameraYaw < 0.0f)
            freeCameraYaw += 360.0f;

        // Mettre à jour les valeurs dans le modèle
        playerModel->setFreeCameraYaw(freeCameraYaw);
        playerModel->setFreeCameraPitch(freeCameraPitch);
    }
}

void InputController::handleCameraChange()
{
    // Passer au mode de caméra suivant
    auto currentMode = playerModel->getCameraMode();
    if (currentMode == THIRD_PERSON_ORBIT)
        playerModel->setCameraMode(FIRST_PERSON);
    else if (currentMode == FIRST_PERSON)
        playerModel->setCameraMode(FREE_CAMERA);
    else
        playerModel->setCameraMode(THIRD_PERSON_ORBIT);

    qDebug() << "Mode de caméra:" 
        << (playerModel->getCameraMode() == FIRST_PERSON ? "Première Personne" : 
            (playerModel->getCameraMode() == THIRD_PERSON_ORBIT ? "Orbite Troisième Personne" : 
             "Caméra Libre"));
}

void InputController::handleImmersiveToggle()
{
    gameModel->toggleImmersiveMode();
    // Le message de débogage est maintenant géré dans la méthode toggleImmersiveMode
}

void InputController::handleCylinderToggle()
{
    gameModel->toggleCylinderVisibility();
    qDebug() << "Visibilité du cylindre:" << (gameModel->isCylinderVisible() ? "Visible" : "Caché");
}

void InputController::handleHandDetectionToggle()
{
    // S'assurer que gameController est disponible
    if (gameController) {
        // Basculer le mode de détection de main via GameController
        gameController->toggleHandDetection();
        
        // Vérifier que le mode a bien été mis à jour
        if (playerModel) {
            HandControlMode mode = playerModel->getHandControlMode();
            qDebug() << "InputController: Mode de contrôle des mains mis à jour -" 
                    << (mode == VIDEO_DETECTION ? "Détection Vidéo" : "Contrôle Clavier");
        }
    } else {
        qDebug() << "ERREUR: gameController non disponible dans InputController::handleHandDetectionToggle";
    }
}

void InputController::handleQuit()
{
    qDebug() << "Fermeture demandée par l'utilisateur";
    // Le parent (MainWindow) devrait se connecter à un signal pour gérer la fermeture
}

void InputController::handleFreeCameraMovement(int key)
{
    float moveSpeed = 0.1f;

    // Calculer les vecteurs de mouvement basés sur l'orientation de la caméra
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

    // Mouvement avant/arrière avec W/S ou Haut/Bas
    if (key == Qt::Key_W || key == Qt::Key_Up) {
        playerModel->setFreeCameraPosition(
            playerModel->getFreeCameraPosition() + forward * moveSpeed);
    }
    else if (key == Qt::Key_S || key == Qt::Key_Down) {
        playerModel->setFreeCameraPosition(
            playerModel->getFreeCameraPosition() - forward * moveSpeed);
    }

    // Mouvement latéral avec A/D ou Gauche/Droite
    else if (key == Qt::Key_A || key == Qt::Key_Left) {
        playerModel->setFreeCameraPosition(
            playerModel->getFreeCameraPosition() - right * moveSpeed);
    }
    else if (key == Qt::Key_D || key == Qt::Key_Right) {
        playerModel->setFreeCameraPosition(
            playerModel->getFreeCameraPosition() + right * moveSpeed);
    }

    // Mouvement vertical avec Q/E
    else if (key == Qt::Key_Q) {
        playerModel->setFreeCameraPosition(
            playerModel->getFreeCameraPosition() - up * moveSpeed);
    }
    else if (key == Qt::Key_E) {
        playerModel->setFreeCameraPosition(
            playerModel->getFreeCameraPosition() + up * moveSpeed);
    }
}

void InputController::handleHandMovement(int key)
{
    // Limites pour la position de la main
    const float MIN_ANGLE = M_PI / 4;         // 45 degrés
    const float MAX_ANGLE = 3 * M_PI / 4;     // 135 degrés
    const float MIN_HEIGHT = 0.5f;
    const float MAX_HEIGHT = 1.5f;
    
    // Pas de mouvement pour les angles et hauteurs
    const float ANGLE_STEP = 0.05f;
    const float HEIGHT_STEP = 0.05f;
    
    // Position actuelle de la main
    float handAngle = playerModel->getHandAngle();
    float handHeight = playerModel->getHandHeight();

    // Gestion des touches pour déplacer la main
    switch (key) {
        case Qt::Key_Left:
            handAngle = qMin(handAngle + ANGLE_STEP, MAX_ANGLE);
            break;
        case Qt::Key_Right:
            handAngle = qMax(handAngle - ANGLE_STEP, MIN_ANGLE);
            break;
        case Qt::Key_Up:
            handHeight = qMin(handHeight + HEIGHT_STEP, MAX_HEIGHT);
            break;
        case Qt::Key_Down:
            handHeight = qMax(handHeight - HEIGHT_STEP, MIN_HEIGHT);
            break;
    }

    // Mettre à jour la position de la main
    playerModel->setHandAngle(handAngle);
    playerModel->setHandHeight(handHeight);
}
