#ifndef PLAYERMODEL_H
#define PLAYERMODEL_H

#include <QObject>
#include <QVector3D>
#include <QPoint>

// Modes de caméra disponibles
enum CameraMode
{
    THIRD_PERSON_ORBIT, // Vue à la troisième personne en orbite
    FIRST_PERSON,       // Vue à la première personne
    FREE_CAMERA         // Caméra libre
};

// Modes de contrôle de la main
enum HandControlMode
{
    KEYBOARD_CONTROL, // Contrôle de la main via le clavier
    VIDEO_DETECTION   // Contrôle de la main via la détection vidéo
};

// Classe gérant les propriétés et l'état du joueur
class PlayerModel : public QObject
{
    Q_OBJECT

public:
    explicit PlayerModel(QObject *parent = nullptr);

    // Position et propriétés du joueur
    QVector3D getPosition() const { return playerPosition; }
    void setPosition(const QVector3D &pos) { playerPosition = pos; }

    // Alias pour les méthodes utilisées par GLRenderer
    QVector3D getPlayerPosition() const { return playerPosition; }
    float getPlayerHeight() const { return playerHeight; }
    float getPlayerRadius() const { return playerRadius; }
    float getPlayerRotation() const { return playerRotation; }

    float getHeight() const { return playerHeight; }
    float getRadius() const { return playerRadius; }
    float getRotation() const { return playerRotation; }
    void setRotation(float rot) { playerRotation = rot; }

    // Position de la main
    float getHandAngle() const { return handAngle; }
    void setHandAngle(float angle);

    float getHandHeight() const { return handHeight; }
    void setHandHeight(float height);

    // Paramètres de la caméra
    CameraMode getCameraMode() const { return cameraMode; }
    void setCameraMode(CameraMode mode) { cameraMode = mode; }

    float getCameraAngle() const { return cameraAngle; }
    void setCameraAngle(float angle) { cameraAngle = angle; }

    // Propriétés de la caméra libre
    QVector3D getFreeCameraPosition() const { return freeCameraPosition; }
    void setFreeCameraPosition(const QVector3D &pos) { freeCameraPosition = pos; }

    float getFreeCameraYaw() const { return freeCameraYaw; }
    void setFreeCameraYaw(float yaw) { freeCameraYaw = yaw; }

    float getFreeCameraPitch() const { return freeCameraPitch; }
    void setFreeCameraPitch(float pitch);

    // Mode de contrôle de la main
    HandControlMode getHandControlMode() const { return handControlMode; }
    void setHandControlMode(HandControlMode mode);

    // Gestion de la souris pour la caméra libre
    bool isMousePressed() const { return mousePressed; }
    void setMousePressed(bool pressed) { mousePressed = pressed; }

    QPoint getLastMousePos() const { return lastMousePos; }
    void setLastMousePos(const QPoint &pos) { lastMousePos = pos; }

signals:
    void handPositionChanged(float angle, float height);
    void cameraModeChanged(CameraMode mode);
    void handControlModeChanged(HandControlMode newMode);

private:
    // Propriétés du joueur
    QVector3D playerPosition;
    float playerHeight;
    float playerRadius;
    float playerRotation;

    // Position de la main
    float handAngle;  // Angle autour du cylindre
    float handHeight; // Hauteur le long du cylindre

    // Propriétés de la caméra
    CameraMode cameraMode;
    float cameraAngle; // Pour le mode orbite

    // Propriétés de la caméra libre
    QVector3D freeCameraPosition;
    float freeCameraYaw;
    float freeCameraPitch;

    // Mode de contrôle
    HandControlMode handControlMode;

    // Propriétés de la souris
    bool mousePressed;
    QPoint lastMousePos;
};

#endif // PLAYERMODEL_H