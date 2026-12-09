#include "../model/PlayerModel.h"
#include <QtMath>
#include <QDebug>

PlayerModel::PlayerModel(QObject *parent)
    : QObject(parent),
      playerPosition(0.0f, 0.0f, -3.0f), // Position du joueur derrière le cylindre
      playerHeight(1.0f),                // Hauteur du joueur
      playerRadius(0.3f),                // Rayon du joueur
      playerRotation(0.0f),              // Rotation initiale (face vers l'avant)
      handAngle(M_PI_2),                 // Angle initial (90 degrés, avant du cylindre)
      handHeight(1.0f),                  // Hauteur initiale au milieu
      cameraMode(FIRST_PERSON),          // Mode caméra par défaut
      cameraAngle(0.0f),                 // Angle initial de la caméra
      freeCameraPosition(0.0f, 1.0f, 5.0f), // Position initiale de la caméra libre
      freeCameraYaw(270.0f),             // Orientation initiale de la caméra libre
      freeCameraPitch(0.0f),             // Angle d'inclinaison initial
      handControlMode(KEYBOARD_CONTROL), // Mode de contrôle par défaut
      mousePressed(false)                // Initialisation de l'état de la souris
{
    // S'assurer que handAngle est dans la plage valide pour un demi-cylindre (0 à PI)
    handAngle = qBound(0.0f, handAngle, static_cast<float>(M_PI));
    
    // Initialiser lastMousePos à (0,0)
    lastMousePos = QPoint(0, 0);
}

void PlayerModel::setHandAngle(float angle)
{
    // Limiter l'angle à la plage valide (1/4 PI à 3/4 PI pour un quart de cylindre)
    handAngle = qBound(static_cast<float>(M_PI/4), angle, static_cast<float>(3*M_PI/4));
    emit handPositionChanged(handAngle, handHeight);
}

void PlayerModel::setHandHeight(float height)
{
    // Limiter la hauteur à la plage valide
    handHeight = qBound(0.5f, height, 1.5f);
    emit handPositionChanged(handAngle, handHeight);
}

void PlayerModel::setFreeCameraPitch(float pitch)
{
    // Limiter l'angle d'inclinaison pour éviter le gimbal lock
    freeCameraPitch = qBound(-89.0f, pitch, 89.0f);
}

void PlayerModel::setHandControlMode(HandControlMode mode)
{
    if (handControlMode != mode) {
        handControlMode = mode;
        qDebug() << "PlayerModel: Mode de contrôle des mains changé à" 
                 << (mode == VIDEO_DETECTION ? "VIDEO_DETECTION" : "KEYBOARD_CONTROL");
        emit handControlModeChanged(mode);
    }
}
